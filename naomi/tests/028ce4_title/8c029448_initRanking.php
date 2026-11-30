<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_starts_offscreen(): void
    {
        $this->setSize('_memset', 4);
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20'), 5);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 4, 6);
        $screen = $this->alloc(0x84);

        $this->call('_initRanking_8c029448')->with($screen, 7, 1);

        $this->shouldCall('_memset')->with($screen, 0, 0x84);
        $this->shouldWriteLong($screen + 0x08, 300);
        $this->shouldWriteLong($screen + 0x00, 0);
        for ($i = 0; $i < 10; $i++) {
            $this->shouldWriteFloat($screen + 0x54 + $i * 4, 640.0);
        }
        $this->shouldWriteFloat($screen + 0x48, 13.0);
        $this->shouldWriteFloat($screen + 0x4c, 0.0);
        $this->shouldWriteLong($screen + 0x10, 7);
        $this->shouldWriteLong($screen + 0x0c, 1);
        $this->shouldWriteLong($screen + 0x7c, 6);
        $this->shouldWriteLong($screen + 0x80, 5);
    }
};
