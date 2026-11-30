<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function screen(int $mode, int $credits0, int $credits1): int
    {
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);
        foreach (['_RouteFreeQuadSheet_8c026a3c', '_ReplayMenuFreeSessionAssets_8c016182'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20'), $credits0);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 4, $credits1);
        $screen = $this->alloc(0x84);
        $this->initUint32($screen + 0x00, $mode);
        $this->initUint32($screen + 0x7c, 2);
        $this->initUint32($screen + 0x80, 0);
        return $screen;
    }

    public function test_runs_the_mode(): void
    {
        $screen = $this->screen(1, 0, 2);

        $this->call('_rankingTask_8c0293dc')->with(0, $screen);

        $this->shouldCall('_rankingSlideIn_8c029334')->with($screen)->andReturn(0);
    }

    public function test_done_returns_to_the_title(): void
    {
        $screen = $this->screen(3, 0, 0);

        $this->call('_rankingTask_8c0293dc')->with(0, $screen);

        $this->shouldCall('_rankingSlideOut_8c02920c')->with($screen)->andReturn(1);
        $this->shouldCall('_RouteFreeQuadSheet_8c026a3c')->with($this->addressOf('_var_rankingSheet_8c1d912c'));
        $this->shouldCall('_ReplayMenuFreeSessionAssets_8c016182');
        $this->shouldCall('_TitleStart_8c015fd6')->with(0);
    }

    public function test_a_service_credit_ends_it(): void
    {
        $screen = $this->screen(2, 0, 3);

        $this->call('_rankingTask_8c0293dc')->with(0, $screen);

        $this->shouldCall('_rankingShown_8c0292d0')->with($screen)->andReturn(0);
        $this->shouldCall('_RouteFreeQuadSheet_8c026a3c')->with($this->addressOf('_var_rankingSheet_8c1d912c'));
        $this->shouldCall('_ReplayMenuFreeSessionAssets_8c016182');
        $this->shouldCall('_TitleStart_8c015fd6')->with(1);
    }

    public function test_a_coin_ends_it(): void
    {
        $screen = $this->screen(0, 1, 2);

        $this->call('_rankingTask_8c0293dc')->with(0, $screen);

        $this->shouldCall('_rankingFadeIn_8c029398')->with($screen)->andReturn(0);
        $this->shouldCall('_RouteFreeQuadSheet_8c026a3c')->with($this->addressOf('_var_rankingSheet_8c1d912c'));
        $this->shouldCall('_ReplayMenuFreeSessionAssets_8c016182');
        $this->shouldCall('_TitleStart_8c015fd6')->with(1);
    }
};
