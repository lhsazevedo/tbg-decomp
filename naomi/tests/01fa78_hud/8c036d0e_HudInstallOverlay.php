<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: on the first segment only.
return new class extends TestCase {
    private function setup(int $segment): void
    {
        $this->setSize('_var_currentSegment_8c228708', 4);
        $this->initUint32($this->addressOf('_var_currentSegment_8c228708'), $segment);
    }

    public function test_later_segment(): void
    {
        $this->setup(1);

        $this->call('_HudInstallOverlay_8c036d0e')->with(1);
    }

    public function test_first_segment(): void
    {
        $this->setup(0);
        $overlay = $this->alloc(0x30);
        $this->initUint32(0xffffec, $overlay);

        $this->call('_HudInstallOverlay_8c036d0e')->with(1);

        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba5e8'),
            $this->addressOf('_overlayTask_8c036cb2'),
            0xfffff0,
            0xffffec,
            0x30,
        );
        $this->shouldCall('_memset')->with($overlay, 0, 0x30);
        $this->shouldWriteLong($overlay + 0x08, 0);
        $this->shouldWriteLong($overlay + 0x10, 1);
        $this->shouldWriteLong($overlay + 0x14, 0);
        $this->shouldWriteLong($overlay + 0x2c, -1 & 0xffffffff);
        $this->shouldWriteLong($this->addressOf('_var_pendingMarkArrow_8c242e30'), -1 & 0xffffffff);
        $this->shouldWriteLong($this->addressOf('_var_phase_8c242e2c'), 0);
    }
};
