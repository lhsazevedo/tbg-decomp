<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_reads_the_stat_of_a_valid_handle(): void
    {
        $this->initSr(0);
        $handle = $this->alloc(0x40);
        $this->initUint32($handle + 4, 2);
        $stat = $this->alloc(4);

        $this->call('_sdMemBlkGetStat')->with($handle, $stat);

        $this->shouldCall('_sdMemBlkCheck')->with($handle)->andReturn(0);
        $this->shouldWriteLong($stat, 2);
        $this->shouldReturn(0);
    }

    public function test_runs_the_server_first_when_entered_masked(): void
    {
        $this->initSr(0xf0);
        $handle = $this->alloc(0x40);
        $this->initUint32($handle + 4, 1);
        $stat = $this->alloc(4);

        $this->call('_sdMemBlkGetStat')->with($handle, $stat);

        $this->shouldCall('_sdMemBlkServer');
        $this->shouldCall('_sdMemBlkCheck')->with($handle)->andReturn(0);
        $this->shouldWriteLong($stat, 1);
        $this->shouldReturn(0);
    }

    public function test_fails_on_a_bad_handle(): void
    {
        $this->initSr(0);
        $handle = $this->alloc(0x40);
        $stat = $this->alloc(4);

        $this->call('_sdMemBlkGetStat')->with($handle, $stat);

        $this->shouldCall('_sdMemBlkCheck')->with($handle)->andReturn(0x07000102);
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdMemBlkGetStat'), 0x07000102);
        $this->shouldReturn(0x07000102);
    }

    public function test_fails_on_a_null_stat(): void
    {
        $this->initSr(0);
        $handle = $this->alloc(0x40);

        $this->call('_sdMemBlkGetStat')->with($handle, 0);

        $this->shouldCall('_sdMemBlkCheck')->with($handle)->andReturn(0);
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdMemBlkGetStat'), 0x07000203);
        $this->shouldReturn(0x07000203);
    }
};
