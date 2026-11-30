<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ATTRACT_GUIDE: the tour ends after 1800 frames, on switch 0x80
// (on free play; else only if nlaCheckCreditEnough agrees, starting a game),
// or when player 0's credit or remain grows past the task's start.
return new class extends TestCase {
    private function state(int $timer, int $freePlay): int
    {
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 0x40, $freePlay);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20'), 3);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 4, 5);
        $state = $this->alloc(0x2c);
        $this->initUint32($state + 0x0c, $timer);
        $this->initUint32($state + 0x20, 3);
        $this->initUint32($state + 0x24, 5);
        return $state;
    }

    public function test_free_play_switch_starts_a_game(): void
    {
        $state = $this->state(10, 1);

        $this->call('_tourWaitPhase_8c0281de')->with($state);

        $this->shouldWriteLong($state + 0x0c, 11);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(1);
        $this->shouldWriteLong($state + 0x28, 2);
        $this->shouldCall('_startExit_8c0281c2')->with($state);
        $this->shouldReturn(0);
    }

    public function test_free_play_waits(): void
    {
        $state = $this->state(10, 1);

        $this->call('_tourWaitPhase_8c0281de')->with($state);

        $this->shouldWriteLong($state + 0x0c, 11);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_switch_with_credit_starts_a_game(): void
    {
        $state = $this->state(10, 0);

        $this->call('_tourWaitPhase_8c0281de')->with($state);

        $this->shouldWriteLong($state + 0x0c, 11);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(1);
        $this->shouldCall('_nlaCheckCreditEnough')->with(0, 0)->andReturn(1);
        $this->shouldCall('_CabinetApplyVolume_8c024294')->with(1);
        $this->shouldWriteLongTo('_var_gameStarted_8c1d9128', 1);
        $this->shouldWriteLong($state + 0x28, 2);
        $this->shouldCall('_startExit_8c0281c2')->with($state);
        $this->shouldReturn(0);
    }

    public function test_no_switch_returns_to_title(): void
    {
        $state = $this->state(10, 0);

        $this->call('_tourWaitPhase_8c0281de')->with($state);

        $this->shouldWriteLong($state + 0x0c, 11);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldWriteLong($state + 0x28, 1);
        $this->shouldReturn(0);
    }

    public function test_new_credit_ends_the_tour(): void
    {
        $state = $this->state(10, 0);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 4, 6);

        $this->call('_tourWaitPhase_8c0281de')->with($state);

        $this->shouldWriteLong($state + 0x0c, 11);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldWriteLong($state + 0x28, 1);
        $this->shouldCall('_startExit_8c0281c2')->with($state);
        $this->shouldReturn(0);
    }

    public function test_times_out(): void
    {
        $state = $this->state(1800, 1);

        $this->call('_tourWaitPhase_8c0281de')->with($state);

        $this->shouldWriteLong($state + 0x0c, 1801);
        $this->shouldCall('_startExit_8c0281c2')->with($state);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldReturn(0);
    }
};
