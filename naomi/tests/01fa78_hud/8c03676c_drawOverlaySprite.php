<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;

// NAOMI_CHANGE_HUD_OVERLAY: a prompt blinks (3 frames on, 3 off) for its
// first 60 frames, then stays on.
return new class extends TestCase {
    private int $overlay;
    private int $ref;

    private function setup(int $shown, int $blinkOn, int $frames): void
    {
        $this->setSize('_var_8c1d8d8c', 12);
        $this->overlay = $this->alloc(0x30);
        $this->initUint32($this->overlay + 0x2c, $shown);
        $this->ref = $this->alloc(4);
        $this->initUint32($this->ref, $this->overlay);
        $this->initUint32($this->addressOf('_var_spriteBlinkOn_8c242e24'), $blinkOn);
        $this->initUint32($this->addressOf('_var_spriteFrames_8c242e28'), $frames);
    }

    public function test_a_new_sprite_restarts_the_blink(): void
    {
        $this->setup(-1, 0, 99);

        $this->call('_drawOverlaySprite_8c03676c')->with($this->ref, 5, 12.0, 34.0);

        $this->shouldWriteLong($this->addressOf('_var_spriteBlinkOn_8c242e24'), 1);
        $this->shouldWriteLong($this->addressOf('_var_spriteFrames_8c242e28'), 0);
        $this->shouldWriteLong($this->overlay + 0x2c, 5);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(12.0, 34.0, -1.0, $this->addressOf('_var_8c1d8d8c'), 5);
        $this->shouldWriteLong($this->addressOf('_var_spriteFrames_8c242e28'), 1);
        $this->shouldCall('__modls')->with(1, 6)->using(new RiroCallingConvention())->andReturn(1);
    }

    public function test_blink_off_frame_toggles_on_the_sixth(): void
    {
        $this->setup(5, 0, 5);

        $this->call('_drawOverlaySprite_8c03676c')->with($this->ref, 5, 0.0, 0.0);

        $this->shouldWriteLong($this->addressOf('_var_spriteFrames_8c242e28'), 6);
        $this->shouldCall('__modls')->with(6, 6)->using(new RiroCallingConvention())->andReturn(0);
        $this->shouldWriteLong($this->addressOf('_var_spriteBlinkOn_8c242e24'), 1);
    }

    public function test_steady_after_60_frames(): void
    {
        $this->setup(5, 0, 61);

        $this->call('_drawOverlaySprite_8c03676c')->with($this->ref, 5, 1.0, 2.0);

        $this->shouldCall('_SpriteDraw_8c014f54')->with(1.0, 2.0, -1.0, $this->addressOf('_var_8c1d8d8c'), 5);
    }
};
