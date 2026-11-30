<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function menu(int $timer): int
    {
        foreach (['_var_isFading_8c226568', '_RenderStartFadeIn_8c022a9c', '_SpriteDraw_8c014f54', '_njSetBackColor'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->initUint32($menu + 0x68, $timer);
        return $menu;
    }

    public function test_draws_while_fading(): void
    {
        $menu = $this->menu(7);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1);

        $this->call('_thirdLogoFadeOut_8c02c06c');

        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 0);
    }

    public function test_fades_the_next_in(): void
    {
        $menu = $this->menu(7);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);

        $this->call('_thirdLogoFadeOut_8c02c06c');

        $this->shouldWriteLong($menu + 0x18, 11);
        $this->shouldWriteLong($menu + 0x68, 0);
        $this->shouldCall('_njSetBackColor')->with(0xdcdcdc, 0xdcdcdc, 0xdcdcdc);
        $this->shouldCall('_RenderStartFadeIn_8c022a9c')->with(10);
    }
};
