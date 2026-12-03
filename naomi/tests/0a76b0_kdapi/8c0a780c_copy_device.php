<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_copies_every_device(): void
    {
        $this->setSize('__mp', 4);
        $mp = $this->alloc(0x10fc);
        $this->initUint32($this->addressOf('__mp'), $mp);
        for ($i = 0; $i < 24; $i++) {
            $m = $mp + 0x28 + $i * 44;
            $this->initUint8($m + 0, $i);
            $this->initUint8($m + 1, $i + 1);
            $this->initUint8($m + 2, $i + 2);
            $this->initUint8($m + 3, $i + 3);
            $this->initUint8($m + 8, $i + 8);
            $this->initUint8($m + 9, $i + 9);
            $this->initUint8($m + 10, $i + 10);
            $this->initUint8($m + 11, $i + 11);
            $this->initUint32($m + 16, 0x8c400000 + $i * 0x400);
            $this->initUint32($m + 20, 0x100 + $i);
        }

        $this->call('_copy_device');

        $device = $this->addressOf('_kdgDevice');
        for ($i = 0; $i < 24; $i++) {
            $k = $device + $i * 24;
            $this->shouldWriteByte($k + 0, $i);
            $this->shouldWriteByte($k + 1, $i + 1);
            $this->shouldWriteByte($k + 2, $i + 2);
            $this->shouldWriteByte($k + 3, $i + 3);
            $this->shouldWriteLong($k + 8, 0x8c400000 + $i * 0x400);
            $this->shouldWriteByte($k + 4, $i + 8);
            $this->shouldWriteByte($k + 5, $i + 9);
            $this->shouldWriteByte($k + 6, $i + 10);
            $this->shouldWriteByte($k + 7, $i + 11);
            $this->shouldWriteLong($k + 12, 0x100 + $i);
        }
    }
};
