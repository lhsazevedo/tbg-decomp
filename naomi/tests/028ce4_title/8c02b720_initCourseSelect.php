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

    // Steering 0x10..0xf0 about 0x80: 5% of 224 is 11. Accelerator
    // 0x20..0xe0: 80% of 192.
    public function test_starts_on_course_1_with_the_thresholds(): void
    {
        $this->setSize('__divls', 4);
        $this->onCall('__divls', function () {
            $this->setRegister(0, $this->getRegister(1)->div($this->getRegister(0)));
        });
        $select = $this->alloc(0x7c);

        $this->call('_initCourseSelect_8c02b720')->with($select);

        $this->shouldCall('_CabinetGetAxisRange_8c0249e4')->with(0)->andReturn($this->range(0xf0, 0x10, 0x80));
        $this->shouldCall('_CabinetGetAxisRange_8c0249e4')->with(1)->andReturn($this->range(0xe0, 0x20, 0x80));
        $this->shouldWriteLong($select + 0x0c, 0);
        $this->shouldWriteLong($select + 0x10, 480);
        $this->shouldCall('__divls');
        $this->shouldWriteLong($select + 0x2c, 0x80 - 11);
        $this->shouldCall('__divls');
        $this->shouldWriteLong($select + 0x30, 0x80 + 11);
        $this->shouldCall('__divls');
        $this->shouldWriteLong($select + 0x34, 153);
        $this->shouldWriteLong($select + 0x14, 1);
    }
};
