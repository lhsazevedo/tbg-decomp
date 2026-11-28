<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN
return new class extends TestCase {
    public function test_clears_the_back_color(): void
    {
        $this->setSize('_njSetBackColor', 4);

        $this->call('_endLoadingScreen_8c026dc0');

        $this->shouldCall('_njSetBackColor')->with(0, 0, 0);
    }
};
