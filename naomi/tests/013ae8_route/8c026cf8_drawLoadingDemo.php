<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: the attract demo's panel, where the
// start switch can begin a game once credits allow it.
return new class extends TestCase {
    private const SHEET = 0x8c300000;

    public function test_no_start_without_credit(): void
    {
        $this->runCase(1, null, 0);
    }

    public function test_no_start_while_the_switch_is_up(): void
    {
        $this->runCase(2, 0, 0);
    }

    public function test_start_switch_begins_a_game(): void
    {
        $this->runCase(2, 1, 0);

        $this->shouldCall('_CabinetApplyVolume_8c024294')->with(1);
        $this->shouldCall('_sdMidiPlay')->with(0xcafe0900, 1, 0, 0);
        $this->shouldWriteLong($this->addressOf('_var_loadingStarted_8c1d90a4'), 1);
        $this->shouldCall('_nlaCheckCreditEnough')->with(0, 0);
    }

    public function test_start_switch_only_once(): void
    {
        $this->runCase(2, 1, 1);
    }

    private function runCase(int $status, ?int $pressed, int $started): void
    {
        $this->setSize('_QuadSpriteDraw_8c027660', 4);
        $this->setSize('_CabinetGetSwitches_8c024c7e', 4);
        $this->setSize('_CabinetApplyVolume_8c024294', 4);
        $this->setSize('_nlaCheckCreditEnough', 4);
        $this->setSize('_sdMidiPlay', 4);
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);
        $this->setSize('_var_loadingStarted_8c1d90a4', 4);
        $this->setSize('_var_midiHandles_8c0fcd28', 4 * 8);

        $this->initUint32($this->addressOf('_var_loadingScreen_8c1a7624'), self::SHEET);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 0x0c, $status);
        $this->initUint32($this->addressOf('_var_loadingStarted_8c1d90a4'), $started);
        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28') + 4, 0xcafe0900);

        $this->call('_drawLoadingDemo_8c026cf8')->with(0);

        $this->shouldCall('_QuadSpriteDraw_8c027660')->with(self::SHEET, 6, 0, 256.0, 144.0, 0.3);
        if ($pressed !== null) {
            $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn($pressed);
        }
    }
};
