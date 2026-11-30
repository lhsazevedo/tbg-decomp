<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ATTRACT_GUIDE: runs the guide's phase (1 once it is done), then
// the same exits as tourWaitPhase but jumping to phase 11, and the frame's
// constant sprites, stop marker and text.
return new class extends TestCase {
    private function res(): int
    {
        return $this->addressOf('_var_8c1d9094') + 4;
    }

    private function state(int $phase, int $freePlay): int
    {
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 0x40, $freePlay);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20'), 3);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 4, 5);
        $this->initUint32($this->addressOf('_var_fuuFrame_8c1bc44c'), unpack('L', pack('f', 4.0))[1]);
        $this->initUint32($this->addressOf('_var_fuuLastFrame_8c1bc450'), unpack('L', pack('f', 10.0))[1]);
        $state = $this->alloc(0x2c);
        $this->initUint32($state + 0x04, $phase);
        $this->initUint32($state + 0x1c, 7);
        $this->initUint32($state + 0x20, 3);
        $this->initUint32($state + 0x24, 5);
        return $state;
    }

    private function frame(float $fuu): void
    {
        $this->shouldWriteFloat($this->addressOf('_var_fuuFrame_8c1bc44c'), $fuu);
        $this->shouldCall('_StopDrawMarker_8c02cd92')->with(0);
        $this->shouldCall('_MessageBoxDrawText_8c02af1c')->with(7);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.0, $this->res(), 0);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $this->res(), 9);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -3.0, $this->res(), 1);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -3.0, $this->res(), 2);
        $this->shouldReturn(0);
    }

    public function test_phase_done(): void
    {
        $state = $this->state(11, 0);

        $this->call('_guideMode_8c0289ac')->with(0xbeba1337, $state);

        $this->shouldCall('_guidePhase11_8c02897e')->with($state)->andReturn(1);
        $this->shouldReturn(1);
    }

    public function test_free_play_switch_starts_a_game(): void
    {
        $state = $this->state(3, 1);

        $this->call('_guideMode_8c0289ac')->with(0xbeba1337, $state);

        $this->shouldCall('_guidePhase3_8c028452')->with($state)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(1);
        $this->shouldCall('_CabinetApplyVolume_8c024294')->with(1);
        $this->shouldWriteLong($state + 0x28, 2);
        $this->shouldWriteLong($state + 0x04, 11);
        $this->frame(5.0);
    }

    public function test_switch_with_credit_starts_a_game(): void
    {
        $state = $this->state(3, 0);

        $this->call('_guideMode_8c0289ac')->with(0xbeba1337, $state);

        $this->shouldCall('_guidePhase3_8c028452')->with($state)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(1);
        $this->shouldCall('_nlaCheckCreditEnough')->with(0, 0)->andReturn(1);
        $this->shouldCall('_CabinetApplyVolume_8c024294')->with(1);
        $this->shouldWriteLongTo('_var_gameStarted_8c1d9128', 1);
        $this->shouldWriteLong($state + 0x28, 2);
        $this->shouldWriteLong($state + 0x04, 11);
        $this->frame(5.0);
    }

    public function test_new_credit_ends_the_guide(): void
    {
        $state = $this->state(3, 0);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20'), 4);
        $this->initUint32($this->addressOf('_var_fuuFrame_8c1bc44c'), unpack('L', pack('f', 9.0))[1]);

        $this->call('_guideMode_8c0289ac')->with(0xbeba1337, $state);

        $this->shouldCall('_guidePhase3_8c028452')->with($state)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldWriteLong($state + 0x28, 1);
        $this->shouldWriteLong($state + 0x04, 11);
        $this->shouldWriteLong($state + 0x28, 1);
        $this->shouldWriteFloat($this->addressOf('_var_fuuFrame_8c1bc44c'), 10.0);
        $this->frame(0.0);
    }

    public function test_last_phases_keep_their_exit(): void
    {
        $state = $this->state(11, 0);

        $this->call('_guideMode_8c0289ac')->with(0xbeba1337, $state);

        $this->shouldCall('_guidePhase11_8c02897e')->with($state)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->frame(5.0);
    }
};
