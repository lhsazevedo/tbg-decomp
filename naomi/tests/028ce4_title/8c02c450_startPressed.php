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

    private function shouldDraw(int $menu): void
    {
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.0, $menu + 0x0c, 6);
        $this->shouldCall('_TitleDrawCoinStatus_8c02bcdc')->with(0);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(302.0, 97.0, -4.5, $menu + 0x0c, 4);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(180.0, 0.0, -4.0, $menu + 0x0c, 2);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 3);
    }

    public function test_counts(): void
    {
        $menu = $this->menu(3);

        $this->call('_startPressed_8c02c450');

        $this->shouldWriteLong($menu + 0x68, 4);
        $this->shouldDraw($menu);
    }

    public function test_fades_out_after_10(): void
    {
        $menu = $this->menu(10);

        $this->call('_startPressed_8c02c450');

        $this->shouldWriteLong($menu + 0x68, 11);
        $this->shouldWriteLong($menu + 0x18, 17);
        $this->shouldCall('_RenderStartFadeOut_8c022b60')->with(10);
        $this->shouldDraw($menu);
    }
};
