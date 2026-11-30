<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function menu(int $fading): int
    {
        foreach (['_var_isFading_8c226568', '_SpriteDraw_8c014f54'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), $fading);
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
        $menu = $this->menu(1);

        $this->call('_titleFadeInDirect_8c02c220');

        $this->shouldDrawTitle($menu);
    }

    public function test_waits_for_start_once_faded_in(): void
    {
        $menu = $this->menu(0);

        $this->call('_titleFadeInDirect_8c02c220');

        $this->shouldWriteLong($menu + 0x18, 15);
        $this->shouldDrawTitle($menu);
    }
};
