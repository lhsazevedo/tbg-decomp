<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;

// NAOMI_CHANGE_HUD_OVERLAY: once the run clock reaches the schedule, game's
// drain comes off the driver points every 30 frames, floored at 0.
return new class extends TestCase {
    private function setup(int $points, int $clock): int
    {
        $runState = $this->alloc(0x9c);
        $this->initUint32($runState + 0x0c, $points);
        $this->initUint32($runState + 0x14, 200);
        $this->initUint32($runState + 0x18, $clock);
        return $runState;
    }

    public function test_on_time(): void
    {
        $runState = $this->setup(50, 100);

        $this->call('_drainLatePoints_8c036b08')->with($runState);

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);
    }

    public function test_late_drains_on_the_second(): void
    {
        $runState = $this->setup(50, 300);

        $this->call('_drainLatePoints_8c036b08')->with($runState);

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);
        $this->shouldCall('_GradeDrawLateBlink_8c042c94');
        $this->shouldCall('__modls')->with(300, 30)->using(new RiroCallingConvention())->andReturn(0);
        $this->shouldWriteLong($runState + 0x0c, 43);
        $this->shouldCall('_CabinetSubtractTally_8c0246ea')->with(-7 & 0xffffffff);
    }

    public function test_late_floors_the_points(): void
    {
        $runState = $this->setup(-3, 301);

        $this->call('_drainLatePoints_8c036b08')->with($runState);

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);
        $this->shouldCall('_GradeDrawLateBlink_8c042c94');
        $this->shouldCall('__modls')->with(301, 30)->using(new RiroCallingConvention())->andReturn(1);
        $this->shouldWriteLong($runState + 0x0c, 0);
    }
};
