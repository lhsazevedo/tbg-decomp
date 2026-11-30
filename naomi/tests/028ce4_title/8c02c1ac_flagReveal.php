<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function initFloat(int $address, float $value): void
    {
        $this->initUint32($address, unpack('L', pack('f', $value))[1]);
    }

    private function menu(float $flagY): int
    {
        $this->setSize('_SpriteDraw_8c014f54', 4);
        $menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->initFloat($menu + 0x24, $flagY);
        return $menu;
    }

    private function shouldDraw(int $menu, float $flagY): void
    {
        $this->shouldCall('_SpriteDraw_8c014f54')->with(302.0, $flagY, -4.5, $menu + 0x0c, 4);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(180.0, 0.0, -4.0, $menu + 0x0c, 2);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 3);
        $this->shouldCall('_TitleDrawCoinStatus_8c02bcdc')->with(0);
    }

    public function test_raises_the_flag(): void
    {
        $menu = $this->menu(167.0);

        $this->call('_flagReveal_8c02c1ac');

        $this->shouldWriteFloat($menu + 0x24, 167.0 - 2.3333333);
        $this->shouldCall('_setStateByCredit_8c02bcf4')->with(15, -1);
        $this->shouldDraw($menu, 167.0 - 2.3333333);
    }

    public function test_waits_for_start_once_raised(): void
    {
        $menu = $this->menu(99.0);

        $this->call('_flagReveal_8c02c1ac');

        $this->shouldWriteFloat($menu + 0x24, 99.0 - 2.3333333);
        $this->shouldCall('_setStateByCredit_8c02bcf4')->with(15, -1);
        $this->shouldWriteLong($menu + 0x18, 15);
        $this->shouldDraw($menu, 99.0 - 2.3333333);
    }
};
