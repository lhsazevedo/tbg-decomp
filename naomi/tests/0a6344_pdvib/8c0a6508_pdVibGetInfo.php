<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    // KDS_VIBRATIONINFO vib, measured
    private int $vib = 0xfffff0;

    public function test_no_vibrator(): void
    {
        $devinfo = $this->alloc(0x78);
        $info = $this->alloc(2);

        $this->call('_pdVibGetInfo')->with(3, $info);

        $this->shouldCall('_kdGetDeviceInfo')->with(3)->andReturn($devinfo);
        $this->shouldCall('_kdDevGetVibrationInfo')->with($this->vib, $devinfo)->andReturn(-1 & 0xffffffff);
        $this->shouldReturn(-2 & 0xffffffff);
    }

    public function test_copies_unit_counts(): void
    {
        $devinfo = $this->alloc(0x78);
        $info = $this->alloc(2);

        $this->call('_pdVibGetInfo')->with(3, $info);

        $this->shouldCall('_kdGetDeviceInfo')->with(3)->andReturn($devinfo);
        $vib = $this->vib;
        $this->shouldCall('_kdDevGetVibrationInfo')->with($this->vib, $devinfo)
            ->do(function () use ($vib) {
                $this->memory->writeUInt32($vib, U32::of(3));
                $this->memory->writeUInt32($vib + 4, U32::of(2));
            })
            ->andReturn(0);
        $this->shouldWriteByte($info, 3);
        $this->shouldWriteByte($info + 1, 2);
        $this->shouldReturn(0);
    }
};
