<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $sinfo;
    private int $info;

    private function resolveSymbols(): void
    {
        $this->sinfo = $this->alloc(0x4);
        $this->info = $this->alloc(0x78);
    }

    public function test_function_missing(): void
    {
        $this->resolveSymbols();

        $this->call('_kdDevGetTimerInfo')->with($this->sinfo, $this->info);

        $this->shouldCall('_kdDevGetFD')->with($this->info, 0x08)->andReturn(0);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_decodes_the_block(): void
    {
        $this->resolveSymbols();
        $fd = $this->info + 8;
        $this->initUint8($fd, 0x1);
        $this->initUint8($fd + 1, 0x2);
        $this->initUint8($fd + 2, 0x3);
        $this->initUint8($fd + 3, 0x4);

        $this->call('_kdDevGetTimerInfo')->with($this->sinfo, $this->info);

        $this->shouldCall('_kdDevGetFD')->with($this->info, 0x08)->andReturn($fd);
        $this->shouldWriteByte($this->sinfo, 1);
        $this->shouldWriteByte($this->sinfo + 0x1, 2);
        $this->shouldWriteByte($this->sinfo + 0x2, 3);
        $this->shouldWriteByte($this->sinfo + 0x3, 4);
        $this->shouldReturn(0);
    }
};
