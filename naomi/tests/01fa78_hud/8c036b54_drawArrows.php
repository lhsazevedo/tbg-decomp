<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: arrows blinking on a 13-frame cycle (drawn while
// the count is at most 6) at the signal mark, at a popup while its frames
// last, and at the drive instruction for 150 frames after one appears.
return new class extends TestCase {
    private int $overlay;

    private function setup(int $cue, int $drive, int $flags, int $markTimer, int $driveTimer, int $blink): void
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3c8);
        $this->setSize('_var_8c1d8d8c', 12);
        $this->setSize('_SpriteDraw_8c014f54', 4);
        $bus = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initUint32($bus + 0x3b4, $cue);
        $this->initUint32($bus + 0x3b0, $drive);
        $this->overlay = $this->alloc(0x30);
        $this->initUint32($this->overlay + 0x00, $flags);
        $this->initUint32($this->overlay + 0x20, $driveTimer);
        $this->initUint32($this->overlay + 0x24, $markTimer);
        $this->initUint32($this->overlay + 0x28, $blink);
    }

    private function arrow(float $x, float $y, int $sprite): void
    {
        $this->shouldCall('_SpriteDraw_8c014f54')->with($x, $y, -2.0, $this->addressOf('_var_8c1d8d8c'), $sprite);
    }

    public function test_signal_and_popup_arrows(): void
    {
        $this->setup(0x01000000, 0, 0, 5, 0, 3);

        $this->call('_drawArrows_8c036b54')->with($this->overlay);

        $this->arrow(156.0, 32.0, 15);
        $this->shouldWriteLong($this->overlay + 0x24, 4);
        $this->arrow(66.0, 72.0, 16);
        $this->shouldWriteLong($this->overlay + 0x28, 4);
        $this->shouldWriteLong($this->overlay + 0x20, -1 & 0xffffffff);
    }

    public function test_drive_mark_arms_its_arrow(): void
    {
        $this->setup(0, 1, 0, 0, 0, 7);

        $this->call('_drawArrows_8c036b54')->with($this->overlay);

        $this->shouldWriteLong($this->overlay + 0x24, -1 & 0xffffffff);
        $this->shouldWriteLong($this->overlay + 0x28, 8);
        $this->shouldWriteLong($this->overlay + 0x20, 150);
        $this->shouldWriteLong($this->overlay + 0x00, 2);
    }

    public function test_drive_arrow_blinks_and_cycle_wraps(): void
    {
        $this->setup(0, 1, 2, 0, 10, 12);

        $this->call('_drawArrows_8c036b54')->with($this->overlay);

        $this->shouldWriteLong($this->overlay + 0x24, -1 & 0xffffffff);
        $this->shouldWriteLong($this->overlay + 0x28, 13);
        $this->shouldWriteLong($this->overlay + 0x28, 0);
        $this->shouldWriteLong($this->overlay + 0x20, 9);
        $this->arrow(534.0, 294.0, 16);
    }
};
