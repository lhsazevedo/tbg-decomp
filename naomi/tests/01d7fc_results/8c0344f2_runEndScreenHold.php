<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_RUN_END_SCREEN: the sprite holds for 60 frames, then
// the screen fades out.
return new class extends TestCase {
    public function test_draws_while_holding(): void
    {
        $this->setUpState(60);

        $this->call('_runEndScreenHold_8c0344f2')->with($this->alloc(0x20), $this->alloc(4));

        $this->shouldWriteLong($this->addressOf('_var_runEndScreen_8c242d6c') + 4, 60);
        $this->shouldDraw();
    }

    public function test_frame_61_starts_the_fade_out(): void
    {
        $this->setUpState(61);

        $this->call('_runEndScreenHold_8c0344f2')->with($this->alloc(0x20), $this->alloc(4));

        $this->shouldWriteLong($this->addressOf('_var_runEndScreen_8c242d6c') + 4, 61);
        $this->shouldWriteLong($this->addressOf('_var_runEndScreen_8c242d6c'), 1);
        $this->shouldCall('_RenderStartFadeOut_8c022b60')->with(20);
        $this->shouldDraw();
    }

    private function setUpState(int $frame): void
    {
        $this->initUint32($this->addressOf('_var_runEndScreen_8c242d6c'), 0);
        $this->initUint32($this->addressOf('_var_runEndScreen_8c242d6c') + 4, $frame - 1);
    }

    private function shouldDraw(): void
    {
        $this->shouldCall('_SpriteDraw_8c014f54')
            ->with(160.0, 160.0, 1.0, $this->addressOf('_var_menuState_8c1bc7a8'), 0);
    }
};
