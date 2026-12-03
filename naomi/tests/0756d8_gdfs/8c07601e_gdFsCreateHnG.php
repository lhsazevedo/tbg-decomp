<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_up_a_free_handle(): void
    {
        $hn = $this->alloc(84);
        $this->initUint16($hn + 76, 0);

        $this->call('_gdFsCreateHnG')->with($hn, 7, 0xb100, 0x1801);

        $this->shouldWriteLong($hn + 4, 7);
        $this->shouldWriteLong($hn + 8, 0xb100);
        $this->shouldWriteLong($hn + 12, 0x1801);
        // sectors, rounded up
        $this->shouldWriteLong($hn + 16, 4);
        foreach ([20, 24, 28, 32, 36, 44, 52, 60, 64, 68] as $offset) {
            $this->shouldWriteLong($hn + $offset, 0);
        }
        $this->shouldWriteWord($hn + 72, 0);
        $this->shouldWriteWord($hn + 74, 0);
        $this->shouldWriteWord($hn + 76, 1);
        // gdg_fs_def_tmode: DMA
        $this->shouldWriteWord($hn + 78, 1);
        $this->shouldWriteWord($hn + 80, 0);
        $this->shouldWriteWord($hn + 82, 0);
        $this->shouldReturn($hn);
    }

    public function test_handle_in_use(): void
    {
        $hn = $this->alloc(84);
        $this->initUint16($hn + 76, 1);

        $this->call('_gdFsCreateHnG')->with($hn, 7, 0xb100, 0x1801);

        $this->shouldReturn(0);
    }
};
