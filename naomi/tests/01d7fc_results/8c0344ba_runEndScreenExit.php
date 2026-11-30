<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_RUN_END_SCREEN: once the fade out ends, back to the
// title.
return new class extends TestCase {
    public function test_draws_while_fading(): void
    {
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1);

        $this->call('_runEndScreenExit_8c0344ba')->with($this->alloc(0x20), $this->alloc(4));

        $this->shouldCall('_SpriteDraw_8c014f54')
            ->with(160.0, 160.0, 1.0, $this->addressOf('_var_menuState_8c1bc7a8'), 0);
    }

    public function test_returns_to_the_title_after_the_fade(): void
    {
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);
        $task = $this->alloc(0x20);

        $this->call('_runEndScreenExit_8c0344ba')->with($task, $this->alloc(4));

        $this->shouldCall('_TaskUninstall_8c014b66')->with($task);
        $this->shouldCall('_ReplayMenuFreeSessionAssets_8c016182');
        $this->shouldCall('_TitleShowStopMap_8c02ad5c')->with(1);
    }
};
