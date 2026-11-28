<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: takes a popup's pending arrow frames; while the
// bus drives, queues the on-time sign (not once late), the arrows and the
// phase's prompt; then the late drain.
return new class extends TestCase {
    private int $overlay;

    private function setup(int $pending, int $driveState, int $clock, int $mode, int $phase): void
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3c8);
        $this->setSize('_var_runState_8c2285c4', 0x9c);
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x2b4, $driveState);
        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x14, 20);
        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x18, $clock);
        $this->initUint32($this->addressOf('_var_pendingMarkArrow_8c242e30'), $pending);
        $this->initUint32($this->addressOf('_var_phase_8c242e2c'), $phase);
        $this->overlay = $this->alloc(0x30);
        $this->initUint32($this->overlay + 0x10, $mode);
    }

    private function queue(string $fn): void
    {
        $this->shouldCall('_RenderQueueDrawAlt_8c038ff0')->with(0, $this->addressOf($fn), $this->overlay);
    }

    public function test_driving_on_time(): void
    {
        $this->setup(90, 1, 10, 1, 2);
        $task = $this->alloc(0x20);

        $this->call('_overlayTask_8c036cb2')->with($task, $this->overlay);

        $this->shouldWriteLong($this->overlay + 0x24, 90);
        $this->shouldWriteLong($this->addressOf('_var_pendingMarkArrow_8c242e30'), -1 & 0xffffffff);
        $this->queue('_drawOnTime_8c036c54');
        $this->queue('_drawArrows_8c036b54');
        $this->queue('_phaseSprite8_8c036a8e');
        $this->shouldCall('_drainLatePoints_8c036b08')->with($this->addressOf('_var_runState_8c2285c4'));
    }

    public function test_driving_late(): void
    {
        $this->setup(-1, 1, 30, 0, 2);
        $task = $this->alloc(0x20);

        $this->call('_overlayTask_8c036cb2')->with($task, $this->overlay);

        $this->queue('_drawArrows_8c036b54');
        $this->queue('_phaseLane_8c0369a4');
        $this->shouldCall('_drainLatePoints_8c036b08')->with($this->addressOf('_var_runState_8c2285c4'));
    }

    public function test_not_driving(): void
    {
        $this->setup(-1, 0, 10, 0, 0);
        $task = $this->alloc(0x20);

        $this->call('_overlayTask_8c036cb2')->with($task, $this->overlay);

        $this->shouldCall('_drainLatePoints_8c036b08')->with($this->addressOf('_var_runState_8c2285c4'));
    }
};
