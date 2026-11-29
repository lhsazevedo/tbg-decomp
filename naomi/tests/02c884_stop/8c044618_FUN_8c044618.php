<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

if (!function_exists('f32')) {
    function f32(float $value): float
    {
        return unpack('f', pack('f', $value))[1];
    }
}

/*
 * NAOMI_CHANGE_UNUSED_STOP_ADVANCE_ATAN2F: StopAdvance from the current
 * segment, with headings from atan2f (radians scaled by 65536 / TWO_PI)
 * instead of njArcTan2. Nothing calls it.
 */
return new class extends TestCase {
    private function quarterTurn(): float
    {
        return f32(f32(6.283184) / 4);
    }

    private function allocStopAreaRecord(float $x, float $z, float $dx, float $dz): int
    {
        $rec = $this->alloc(0x14);
        $this->initUint32($rec + 4, unpack('L', pack('f', $x))[1]);
        $this->initUint32($rec + 8, unpack('L', pack('f', $z))[1]);
        $this->initUint32($rec + 0xc, unpack('L', pack('f', $dx))[1]);
        $this->initUint32($rec + 0x10, unpack('L', pack('f', $dz))[1]);
        return $rec;
    }

    private function initFlags(array $activeIndices): void
    {
        $base = $this->addressOf('_var_segmentHasStop_8c2286a4');
        for ($i = 0; $i < 24; $i++) {
            $this->initUint32($base + $i * 4, in_array($i, $activeIndices, true) ? 1 : 0);
        }
    }

    public function test_nextHeadingSignExtends(): void
    {
        $this->setSize('_atan2f', 4);
        $this->initFlags([6]);
        $this->initUint32($this->addressOf('_var_currentSegment_8c228708'), 5);

        $rec1 = $this->allocStopAreaRecord(0.0, 0.0, 0.0, 1.0);
        $rec2 = $this->allocStopAreaRecord(10.0, 20.0, 1.0, 0.0);

        $this->call('_FUN_8c044618')->with();

        $this->shouldCall('_StopGetArea_8c02cd7a')->with(5)->andReturn($rec1);
        $this->shouldCall('_atan2f')->with(0.0, 1.0)->andReturn(0.0);
        $this->shouldWriteLongTo('_var_currentStopHeading_8c2288fc', 0x8000);

        $this->shouldWriteLongTo('_var_nextStopSegment_8c228710', 6);
        $this->shouldCall('_StopGetArea_8c02cd7a')->with(6)->andReturn($rec2);

        $base = $this->addressOf('_var_nextStopPoint_8c228900');
        $this->shouldWriteFloat($base + 0, 10.0);
        $this->shouldWriteFloat($base + 8, 20.0);

        $this->shouldCall('_atan2f')->with(1.0, 0.0)->andReturn($this->quarterTurn());
        $this->shouldWriteLongTo('_var_nextStopHeading_8c228714', 0xc000);
        $this->shouldWriteLongTo('_var_nextStopHeading_8c228714', -0x4000);
    }

    public function test_skipsSegmentsWithoutStops(): void
    {
        $this->setSize('_atan2f', 4);
        $this->initFlags([5]);
        $this->initUint32($this->addressOf('_var_currentSegment_8c228708'), 2);

        $rec1 = $this->allocStopAreaRecord(0.0, 0.0, 0.0, 1.0);
        $rec2 = $this->allocStopAreaRecord(1.0, 2.0, -1.0, 0.0);

        $this->call('_FUN_8c044618')->with();

        $this->shouldCall('_StopGetArea_8c02cd7a')->with(2)->andReturn($rec1);
        $this->shouldCall('_atan2f')->with(0.0, 1.0)->andReturn(0.0);
        $this->shouldWriteLongTo('_var_currentStopHeading_8c2288fc', 0x8000);

        $this->shouldWriteLongTo('_var_nextStopSegment_8c228710', 3);
        $this->shouldWriteLongTo('_var_nextStopSegment_8c228710', 4);
        $this->shouldWriteLongTo('_var_nextStopSegment_8c228710', 5);
        $this->shouldCall('_StopGetArea_8c02cd7a')->with(5)->andReturn($rec2);

        $base = $this->addressOf('_var_nextStopPoint_8c228900');
        $this->shouldWriteFloat($base + 0, 1.0);
        $this->shouldWriteFloat($base + 8, 2.0);

        $this->shouldCall('_atan2f')->with(-1.0, 0.0)->andReturn(-$this->quarterTurn());
        $this->shouldWriteLongTo('_var_nextStopHeading_8c228714', 0x4000);
    }
};
