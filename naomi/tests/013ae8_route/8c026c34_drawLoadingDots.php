<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: nine dots, a gap stepping along them
// every 3 frames.
return new class extends TestCase {
    private const SHEET = 0x8c300000;

    public function test_gap_on_the_first_dot(): void
    {
        $this->runWithFrame(0, 1, 0);
    }

    public function test_gap_moves_along(): void
    {
        $this->runWithFrame(7, 8, 2);
    }

    public function test_frame_wraps(): void
    {
        $screen = $this->resolve();
        $this->initUint32($screen + 0x10, 27);

        $this->call('_drawLoadingDots_8c026c34');

        $this->shouldWriteLong($screen + 0x10, 28);
        $this->shouldWriteLong($screen + 0x10, 0);
        $this->shouldCall('__divls')->with(0, 3)->using(new RiroCallingConvention())->andReturn(0);
        $this->expectDots(0);
    }

    private function runWithFrame(int $frame, int $next, int $gap): void
    {
        $screen = $this->resolve();
        $this->initUint32($screen + 0x10, $frame);

        $this->call('_drawLoadingDots_8c026c34');

        $this->shouldWriteLong($screen + 0x10, $next);
        $this->shouldCall('__divls')->with($next, 3)->using(new RiroCallingConvention())->andReturn($gap);
        $this->expectDots($gap);
    }

    private function expectDots(int $gap): void
    {
        for ($i = 0; $i < 9; $i++) {
            if ($i !== $gap) {
                $this->shouldCall('_QuadSpriteDraw_8c027660')->with(self::SHEET, 4, 0, 512.0 - $i * 32.0, 304.0, 0.3);
            }
        }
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
