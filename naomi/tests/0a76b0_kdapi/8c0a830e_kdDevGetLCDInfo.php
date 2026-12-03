<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $sinfo;
    private int $info;

    private function resolveSymbols(): void
    {
        $this->sinfo = $this->alloc(0x8);
        $this->info = $this->alloc(0x78);
    }

    public function test_function_missing(): void
    {
        $this->resolveSymbols();

        $this->call('_kdDevGetLCDInfo')->with($this->sinfo, $this->info);

        $this->shouldCall('_kdDevGetFD')->with($this->info, 0x04)->andReturn(0);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_decodes_the_block(): void
    {
        $this->resolveSymbols();
        $fd = $this->info + 8;
        $this->initUint8($fd, 0x0);
        $this->initUint8($fd + 1, 0x5);
        $this->initUint8($fd + 2, 0x10);
        $this->initUint8($fd + 3, 0xa0);

        $this->call('_kdDevGetLCDInfo')->with($this->sinfo, $this->info);

        $this->shouldCall('_kdDevGetFD')->with($this->info, 0x04)->andReturn($fd);
        $this->shouldWriteWord($this->sinfo, 1);
        $this->shouldWriteWord($this->sinfo + 0x2, 0xc0);
        $this->shouldWriteWord($this->sinfo + 0x4, 1);
        $this->shouldWriteByte($this->sinfo + 0x6, 2);
        $this->shouldWriteByte($this->sinfo + 0x7, 1);
        $this->shouldReturn(0);
    }
};
