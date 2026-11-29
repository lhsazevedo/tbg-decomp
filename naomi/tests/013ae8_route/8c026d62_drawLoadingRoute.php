<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: the route's map, at the current segment
// on a segment reload.
return new class extends TestCase {
    private const SHEET = 0x8c300000;

    public function test_shinjuku_first_segment(): void
    {
        $this->runCase(0, 0, 3);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with(self::SHEET, 0, 0, 256.0, 144.0, 0.3);
    }

    public function test_wangan_current_segment(): void
    {
        $this->runCase(1, 1, 3);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with(self::SHEET, 1, 3, 256.0, 144.0, 0.3);
    }

    public function test_ome_draws_nothing(): void
    {
        $this->runCase(2, 1, 3);
    }

    private function runCase(int $route, int $arg, int $segment): void
    {
        $this->setSize('_QuadSpriteDraw_8c027660', 4);
        $this->setSize('_var_currentSegment_8c228708', 4);
        $this->setSize('_var_currentCourse_8c1bb868', 0x54);

        $config = $this->alloc(0x08);
        $this->initUint32($config, $route);
        $this->initUint32($this->addressOf('_var_currentCourse_8c1bb868'), 4);
        $this->initUint32($this->addressOf('_init_courseTable_8c043ca4') + 4 * 4, $config);
        $this->initUint32($this->addressOf('_var_currentSegment_8c228708'), $segment);
        $this->initUint32($this->addressOf('_var_loadingScreen_8c1a7624'), self::SHEET);

        $this->call('_drawLoadingRoute_8c026d62')->with($arg);
    }
};
