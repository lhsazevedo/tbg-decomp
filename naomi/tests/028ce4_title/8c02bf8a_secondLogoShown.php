<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function menu(int $timer): int
    {
        foreach (['_RenderStartFadeOut_8c022b60', '_SpriteDraw_8c014f54'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->initUint32($menu + 0x68, $timer);
        return $menu;
    }

    public function test_counts_down(): void
    {
        $menu = $this->menu(1);

        $this->call('_secondLogoShown_8c02bf8a');

        $this->shouldWriteLong($menu + 0x68, 0);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 5);
    }

    public function test_fades_out_after_it(): void
    {
        $menu = $this->menu(0);

        $this->call('_secondLogoShown_8c02bf8a');

        $this->shouldWriteLong($menu + 0x68, -1);
        $this->shouldWriteLong($menu + 0x18, 7);
        $this->shouldWriteLong($menu + 0x68, 0);
        $this->shouldCall('_RenderStartFadeOut_8c022b60')->with(20);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 5);
    }
};
