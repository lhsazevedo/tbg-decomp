<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: the timer counts down as its bar, which
// blinks every 10 frames.
return new class extends TestCase {
    private const SHEET = 0x8c300000;

    public function test_bar_lit(): void
    {
        $this->runWithTimer(15, 14, 0);
    }

    public function test_bar_blinks(): void
    {
        $this->runWithTimer(5, 4, 1);
    }

    /** At zero the bar stays lit. */
    public function test_bar_lit_at_zero(): void
    {
        $this->runWithTimer(1, 0, 0);
    }

    public function test_clamps_at_zero(): void
    {
        $screen = $this->resolve();
        $this->initUint32($screen + 0x0c, 0);

        $this->call('_drawLoadingTimer_8c026baa');

        $this->shouldWriteLong($screen + 0x0c, 0xffffffff);
        $this->shouldWriteLong($screen + 0x0c, 0);
        $this->shouldCall('__divls')->with(0, 10)->using(new RiroCallingConvention())->andReturn(0);
        $this->expectBar(0, 0);
    }

    private function runWithTimer(int $timer, int $next, int $uv): void
    {
        $screen = $this->resolve();
        $this->initUint32($screen + 0x0c, $timer);

        $this->call('_drawLoadingTimer_8c026baa');

        $this->shouldWriteLong($screen + 0x0c, $next);
        $this->shouldCall('__divls')->with($next, 10)->using(new RiroCallingConvention())->andReturn(intdiv($next, 10));
        $this->expectBar($next, $uv);
    }

    private function expectBar(int $timer, int $uv): void
    {
        $x = 288.0 + $timer * 1.4888889;
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with(self::SHEET, 5, $uv, $x, 232.0, 0.3);
    }

    private function resolve(): int
    {
        $this->setSize('_QuadSpriteDraw_8c027660', 4);
        $this->setSize('__divls', 4);
        $screen = $this->addressOf('_var_loadingScreen_8c1a7624');
        $this->initUint32($screen, self::SHEET);

        return $screen;
    }
};
