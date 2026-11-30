<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\Arguments\Struct;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function range(int $max, int $min, int $center): Struct
    {
        $range = $this->allocStruct(4);
        $this->initUint8($range->address + 0, $max);
        $this->initUint8($range->address + 1, $min);
        $this->initUint8($range->address + 2, $center);
        $this->initUint8($range->address + 3, 0);
        return $range;
    }

    // Steering 0x10..0xf0 about 0x80: 5% of 224 is 11. Accelerator 0x20..0xe0
    // and brake 0x18..0xc0: 80% of 192 and 168.
    public function test_clears_the_entry_and_sets_the_thresholds(): void
    {
        $this->setSize('_memset', 4);
        $this->setSize('__divls', 4);
        $this->onCall('__divls', function () {
            $this->setRegister(0, $this->getRegister(1)->div($this->getRegister(0)));
        });
        $entry = $this->alloc(0xc4);

        $this->call('_initNameEntry_8c02a138')->with($entry, 1, 6, 2);

        $this->shouldCall('_CabinetGetAxisRange_8c0249e4')->with(0)->andReturn($this->range(0xf0, 0x10, 0x80));
        $this->shouldCall('_CabinetGetAxisRange_8c0249e4')->with(1)->andReturn($this->range(0xe0, 0x20, 0x80));
        $this->shouldCall('_CabinetGetAxisRange_8c0249e4')->with(2)->andReturn($this->range(0xc0, 0x18, 0x80));
        $this->shouldCall('_memset')->with($entry, 0, 0xc4);
        $this->shouldWriteLong($entry + 0x00, 0);
        $this->shouldWriteLong($entry + 0x04, 1);
        $this->shouldWriteLong($entry + 0x08, 6);
        $this->shouldWriteFloat($entry + 0x18 + 0x14, 0.0);
        $this->shouldWriteLong($entry + 0x18 + 0x00, 3);
        $this->shouldWriteLong($entry + 0x18 + 0x08, 27);
        $this->shouldWriteLong($entry + 0x58 + 0x0c, 930);
        $this->shouldWriteByte($entry + 0xb8 + 0x04, 0xff);
        $this->shouldWriteByte($entry + 0xb8 + 0x05, 0xff);
        $this->shouldWriteByte($entry + 0xb8 + 0x06, 0xff);
        $this->shouldCall('__divls');
        $this->shouldWriteByte($entry + 0x14, 0x80 + 11);
        $this->shouldCall('__divls');
        $this->shouldWriteByte($entry + 0x15, 0x80 - 11);
        $this->shouldCall('__divls');
        $this->shouldWriteByte($entry + 0x16, 153);
        $this->shouldCall('__divls');
        $this->shouldWriteByte($entry + 0x17, 134);
        $this->shouldWriteLong($entry + 0x0c, 0xff);
        $this->shouldWriteLong($entry + 0x10, 2);
    }
};
