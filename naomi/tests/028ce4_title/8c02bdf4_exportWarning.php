<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function menu(int $fading, int $timer): int
    {
        foreach (['_var_isFading_8c226568', '_njPrint'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), $fading);
        $menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->initUint32($menu + 0x68, $timer);
        return $menu;
    }

    public function test_waits_for_the_fade(): void
    {
        $this->menu(1, 5);

        $this->call('_exportWarning_8c02bdf4');
    }

    public function test_prints_the_warning(): void
    {
        $menu = $this->menu(0, 5);

        $this->call('_exportWarning_8c02bdf4');

        $this->shouldWriteLong($menu + 0x68, 4);
        foreach ([4, 7, 9, 11, 13, 15, 17, 19] as $row) {
            $this->shouldCall('_njPrint')->with($row);
        }
    }

    public function test_goes_to_the_logos_after_it(): void
    {
        $menu = $this->menu(0, 1);

        $this->call('_exportWarning_8c02bdf4');

        $this->shouldWriteLong($menu + 0x68, 0);
        $this->shouldWriteLong($menu + 0x68, 90);
        $this->shouldWriteLong($menu + 0x18, 2);
    }
};
