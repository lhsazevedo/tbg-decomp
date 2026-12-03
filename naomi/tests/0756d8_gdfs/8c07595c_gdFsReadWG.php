<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    private function work(): void
    {
        $wk = $this->alloc(0x1080);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk + 20, 0x8c301000);
    }

    public function test_reads_through_the_system_handle(): void
    {
        $this->work();

        $this->call('_gdFsReadWG')->with(0xb06e, 3, 0x8c320000);

        $this->shouldCall('_gdFsReopenHn')->with(0x8c301000, 0, 0xb06e, 3 * 2048)->andReturn(0x8c302000);
        $this->shouldCall('_gdFsRead')->with(0x8c302000, 3, 0x8c320000)->andReturn(-19 & 0xffffffff);
        $this->shouldReturn(-19 & 0xffffffff);
    }

    public function test_system_handle_busy(): void
    {
        $this->work();

        $this->call('_gdFsReadWG')->with(0xb06e, 3, 0x8c320000);

        $this->shouldCall('_gdFsReopenHn')->with(0x8c301000, 0, 0xb06e, 3 * 2048)->andReturn(0);
        $this->shouldReturn(-13 & 0xffffffff);
    }
};
