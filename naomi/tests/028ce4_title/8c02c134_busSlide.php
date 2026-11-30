<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function initFloat(int $address, float $value): void
    {
        $this->initUint32($address, unpack('L', pack('f', $value))[1]);
    }

    private int $task = 0x00c0ffe0;
    private int $state = 0x00c0ffd0;

    private function menu(float $busX): int
    {
        $this->setSize('_SpriteDraw_8c014f54', 4);
        $menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->initFloat($menu + 0x20, $busX);
        return $menu;
    }

    public function test_slides_the_bus(): void
    {
        $menu = $this->menu(200.0);

        $this->call('_busSlide_8c02c134')->with($this->task, $this->state);

        $this->shouldWriteFloat($menu + 0x20, 200.0 - 5.111111);
        $this->shouldCall('_setStateByCredit_8c02bcf4')->with(15, -1);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(200.0 - 5.111111, 0.0, -4.0, $menu + 0x0c, 2);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 3);
        $this->shouldCall('_TitleDrawCoinStatus_8c02bcdc')->with(0);
    }

    public function test_reveals_the_flag_once_landed(): void
    {
        $menu = $this->menu(185.0);

        $this->call('_busSlide_8c02c134')->with($this->task, $this->state);

        $this->shouldWriteFloat($menu + 0x20, 185.0 - 5.111111);
        $this->shouldCall('_setStateByCredit_8c02bcf4')->with(15, -1);
        $this->shouldWriteLong($menu + 0x18, 13);
        $this->shouldWriteFloat($menu + 0x24, 167.0);
        $this->shouldCall('_flagReveal_8c02c1ac')->with($this->task, $this->state);
        $this->shouldCall('_TitleDrawCoinStatus_8c02bcdc')->with(0);
    }
};
