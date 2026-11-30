<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $task = 0x00c0ffe0;

    private function menu(int $fading, int $adxPlaying): int
    {
        foreach (['_VmSelectUpdateAllStatus_8c019550', '_init_saveNames_8c044d50', '_var_isFading_8c226568',
            '_init_adxPlaying_8c03bd80', '_var_titleActive_8c1bb8c4', '_TaskUninstall_8c014b66',
            '_ReplayMenuFreeSessionAssets_8c016182', '_CabinetInstallMotorSetup_8c024514',
            '_CabinetApplyVolume_8c024294', '_AttractStart_8c0159ac', '_SpriteDraw_8c014f54'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), $fading);
        $this->initUint32($this->addressOf('_init_adxPlaying_8c03bd80'), $adxPlaying);
        return $this->addressOf('_var_menuState_8c1bc7a8');
    }

    private function shouldDrawTitle(int $menu): void
    {
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.0, $menu + 0x0c, 6);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(302.0, 97.0, -4.5, $menu + 0x0c, 4);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(180.0, 0.0, -4.0, $menu + 0x0c, 2);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 3);
        $this->shouldCall('_TitleDrawCoinStatus_8c02bcdc')->with(0);
    }

    public function test_draws_while_fading(): void
    {
        $menu = $this->menu(1, 0);

        $this->call('_startPressedFadeOut_8c02c4ce')->with($this->task, 0);

        $this->shouldCall('_VmSelectUpdateAllStatus_8c019550')->with($this->addressOf('_init_saveNames_8c044d50'), 3);
        $this->shouldDrawTitle($menu);
    }

    public function test_waits_for_the_music(): void
    {
        $this->menu(0, 1);

        $this->call('_startPressedFadeOut_8c02c4ce')->with($this->task, 0);

        $this->shouldCall('_VmSelectUpdateAllStatus_8c019550')->with($this->addressOf('_init_saveNames_8c044d50'), 3);
    }

    public function test_goes_to_the_motor_setup(): void
    {
        $this->menu(0, 0);

        $this->call('_startPressedFadeOut_8c02c4ce')->with($this->task, 0);

        $this->shouldCall('_VmSelectUpdateAllStatus_8c019550')->with($this->addressOf('_init_saveNames_8c044d50'), 3);
        $this->shouldWriteLong($this->addressOf('_var_titleActive_8c1bb8c4'), 0);
        $this->shouldCall('_TaskUninstall_8c014b66')->with($this->task);
        $this->shouldCall('_ReplayMenuFreeSessionAssets_8c016182');
        $this->shouldCall('_CabinetInstallMotorSetup_8c024514');
    }
};
