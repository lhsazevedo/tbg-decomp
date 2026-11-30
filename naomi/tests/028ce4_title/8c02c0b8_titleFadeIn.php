<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function menu(int $fading): int
    {
        foreach (['_var_isFading_8c226568', '_SndPlayAdx_8c010cd6', '_CabinetInstallIdCheck_8c02426a',
            '_SpriteDraw_8c014f54'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), $fading);
        return $this->addressOf('_var_menuState_8c1bc7a8');
    }

    public function test_draws_while_fading(): void
    {
        $menu = $this->menu(1);

        $this->call('_titleFadeIn_8c02c0b8');

        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 3);
        $this->shouldCall('_TitleDrawCoinStatus_8c02bcdc')->with(0);
    }

    public function test_starts_the_bus_once_faded_in(): void
    {
        $menu = $this->menu(0);

        $this->call('_titleFadeIn_8c02c0b8');

        $this->shouldCall('_setStateByCredit_8c02bcf4')->with(15, 12);
        $this->shouldWriteFloat($menu + 0x20, 640.0);
        $this->shouldCall('_SndPlayAdx_8c010cd6')->with(0, 0);
        $this->shouldCall('_CabinetInstallIdCheck_8c02426a');
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 3);
        $this->shouldCall('_TitleDrawCoinStatus_8c02bcdc')->with(0);
    }
};
