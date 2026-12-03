<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $sinfo;
    private int $info;

    private function resolveSymbols(): void
    {
        $this->sinfo = $this->alloc(0xc);
        $this->info = $this->alloc(0x78);
    }

    public function test_function_missing(): void
    {
        $this->resolveSymbols();

        $this->call('_kdDevGetStorageInfo')->with($this->sinfo, $this->info);

        $this->shouldCall('_kdDevGetFD')->with($this->info, 0x02)->andReturn(0);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_decodes_the_block(): void
    {
        $this->resolveSymbols();
        $fd = $this->info + 8;
        $this->initUint8($fd, 0x0);
        $this->initUint8($fd + 1, 0xf);
        $this->initUint8($fd + 2, 0x41);
        $this->initUint8($fd + 3, 0x80);

        $this->call('_kdDevGetStorageInfo')->with($this->sinfo, $this->info);

        $this->shouldCall('_kdDevGetFD')->with($this->info, 0x02)->andReturn($fd);
        $this->shouldWriteWord($this->sinfo, 1);
        $this->shouldWriteWord($this->sinfo + 0x2, 0x200);
        $this->shouldWriteWord($this->sinfo + 0x4, 4);
        $this->shouldWriteWord($this->sinfo + 0x6, 1);
        $this->shouldWriteWord($this->sinfo + 0x8, 1);
        $this->shouldReturn(0);
    }
};
