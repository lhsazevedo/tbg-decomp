<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function menu(int $timer): int
    {
        foreach (['_var_isFading_8c226568', '_SpriteDraw_8c014f54', '_CabinetMarkWarningShown_8c024996'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->initUint32($menu + 0x68, $timer);
        return $menu;
    }

    public function test_waits_for_the_fade(): void
    {
        $menu = $this->menu(7);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1);

        $this->call('_firstLogoFadeIn_8c02beac');

        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 1);
    }

    public function test_shows_it_once_faded_in(): void
    {
        $menu = $this->menu(7);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);

        $this->call('_firstLogoFadeIn_8c02beac');

        $this->shouldWriteLong($menu + 0x18, 3);
        $this->shouldWriteLong($menu + 0x68, 90);
        $this->shouldCall('_CabinetMarkWarningShown_8c024996');
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 1);
    }
};
