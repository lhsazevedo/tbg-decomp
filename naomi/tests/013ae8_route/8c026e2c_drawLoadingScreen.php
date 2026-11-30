<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: the screen's frame, then the route's map
// or, in the attract demo, its panel (init_8c061edc).
return new class extends TestCase {
    private const SHEET = 0x8c300000;
    private const TEXLIST = 0x8c300100;

    public function test_draws_the_route(): void
    {
        $this->runCase(0, 1);

        $this->shouldCall('_drawLoadingRoute_8c026d62')->with(1);
        $this->shouldCall('_njQuadTextureEnd');
    }

    public function test_draws_the_demo(): void
    {
        $this->runCase(1, 0);

        $this->shouldCall('_drawLoadingDemo_8c026cf8')->with(0);
        $this->shouldCall('_njQuadTextureEnd');
        $this->shouldCall('_TitleDrawPrompt_8c02b8d4')->with(2);
        $this->shouldCall('_TitleDrawCredits_8c02baec')->with(1);
    }

    private function runCase(int $attractDemo, int $arg): void
    {
        foreach ([
            '_njSetTexture', '_njQuadTextureStart', '_njSetQuadTexture', '_njQuadTextureEnd',
            '_QuadSpriteDraw_8c027660', '_TitleDrawPrompt_8c02b8d4', '_TitleDrawCredits_8c02baec', '_var_isAttractDemo_8c1bb8d4',
        ] as $sym) {
            $this->setSize($sym, 4);
        }

        $screen = $this->addressOf('_var_loadingScreen_8c1a7624');
        $this->initUint32($screen + 0x00, self::SHEET);
        $this->initUint32($screen + 0x04, self::TEXLIST);
        $this->initUint32($this->addressOf('_var_isAttractDemo_8c1bb8d4'), $attractDemo);

        $this->call('_drawLoadingScreen_8c026e2c')->with($arg);

        $this->shouldCall('_njSetTexture')->with(self::TEXLIST);
        $this->shouldCall('_njQuadTextureStart')->with(1);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0xffffffff);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with(self::SHEET, 2, 0, 48.0, 32.0, 0.3);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with(self::SHEET, 3, 0, 246.0, 224.0, 0.3);
        $this->shouldCall('_drawLoadingTimer_8c026baa');
        $this->shouldCall('_drawLoadingDots_8c026c34');
    }
};
