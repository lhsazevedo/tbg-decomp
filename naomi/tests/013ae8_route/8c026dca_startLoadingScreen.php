<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: a 90-frame hold on the screen's back color.
return new class extends TestCase {
    public function test_starts_the_timer_and_sets_the_back_color(): void
    {
        $this->setSize('_njSetBackColor', 4);
        $screen = $this->addressOf('_var_loadingScreen_8c1a7624');

        $this->call('_startLoadingScreen_8c026dca');

        $this->shouldWriteLong($screen + 0x0c, 90);
        $this->shouldWriteLong($screen + 0x10, 0);
        $this->shouldCall('_njSetBackColor')->with(0xfff5b757, 0xfff5b757, 0xfff5b757);
    }
};
