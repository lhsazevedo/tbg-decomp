<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function menu(int $tampered, int $counter): int
    {
        foreach (['_var_tampered_8c173ca8', '_rand', '_syMalloc', '_CabinetGetSwitches_8c024c7e', '_nlaCheckCreditEnough',
            '_SndStartAdxFadeOut_8c010bae', '_RenderStartFadeOut_8c022b60', '_SpriteDraw_8c014f54',
            '__modls'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $this->initUint32($this->addressOf('_var_tampered_8c173ca8'), $tampered);
        $menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->initUint32($menu + 0x64, $counter);
        return $menu;
    }

    private function shouldDrawTitle(int $menu): void
    {
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.0, $menu + 0x0c, 6);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(302.0, 97.0, -4.5, $menu + 0x0c, 4);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(180.0, 0.0, -4.0, $menu + 0x0c, 2);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $menu + 0x0c, 3);
        $this->shouldCall('_TitleDrawCoinStatus_8c02bcdc')->with(0);
    }

    private function shouldMod(int $dividend, int $result): void
    {
        $this->shouldCall('__modls')->with($dividend, 7)->using(new RiroCallingConvention())->andReturn($result);
    }

    public function test_waits(): void
    {
        $menu = $this->menu(0, 5);

        $this->call('_pressStart_8c02c320');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldWriteLong($menu + 0x64, 6);
        $this->shouldDrawTitle($menu);
    }

    public function test_a_start_without_a_credit_keeps_waiting(): void
    {
        $menu = $this->menu(0, 5);

        $this->call('_pressStart_8c02c320');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0x80);
        $this->shouldCall('_nlaCheckCreditEnough')->with(0, 0)->andReturn(0);
        $this->shouldWriteLong($menu + 0x64, 6);
        $this->shouldDrawTitle($menu);
    }

    public function test_start_with_a_credit_starts_the_game(): void
    {
        $menu = $this->menu(0, 5);

        $this->call('_pressStart_8c02c320');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0x80);
        $this->shouldCall('_nlaCheckCreditEnough')->with(0, 0)->andReturn(1);
        $this->shouldCall('_acceptStart_8c02c290');
        $this->shouldDrawTitle($menu);
    }

    public function test_times_out_to_the_attract(): void
    {
        $menu = $this->menu(0, 750);

        $this->call('_pressStart_8c02c320');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldWriteLong($menu + 0x64, 751);
        $this->shouldWriteLong($menu + 0x18, 18);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(0);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(1);
        $this->shouldCall('_RenderStartFadeOut_8c022b60')->with(60);
        $this->shouldDrawTitle($menu);
    }

    public function test_tampered_leaks_on_a_multiple_of_7(): void
    {
        $menu = $this->menu(1, 5);

        $this->call('_pressStart_8c02c320');

        // 23593 / 32768 * 10 = 7.2
        $this->shouldCall('_rand')->andReturn(23593);
        $this->shouldMod(7, 0);
        $this->shouldCall('_syMalloc')->with(0x1400);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldWriteLong($menu + 0x64, 6);
        $this->shouldDrawTitle($menu);
    }

    public function test_tampered_otherwise_does_not(): void
    {
        $menu = $this->menu(1, 5);

        $this->call('_pressStart_8c02c320');

        $this->shouldCall('_rand')->andReturn(16384);
        $this->shouldMod(5, 5);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldWriteLong($menu + 0x64, 6);
        $this->shouldDrawTitle($menu);
    }
};
