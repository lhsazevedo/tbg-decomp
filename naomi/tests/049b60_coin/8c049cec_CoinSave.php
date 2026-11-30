<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(int $disabled, int $coins, int $frame): void
    {
        $this->setSize('_var_8c252670', 4);
        $this->setSize('_var_newCoins_8c2620fc', 4);
        $this->setSize('_FUN_8c048222', 4);
        $this->setSize('_FUN_8c049b22', 4);
        $this->setSize('_FUN_8c049afe', 4);
        $this->initUint32($this->addressOf('_var_8c252670'), $disabled);
        $this->initUint32($this->addressOf('_var_newCoins_8c2620fc'), $coins);
        $this->initUint32($this->addressOf('_var_clockFrame_8c2535fc'), $frame);
    }

    public function test_disabled_does_nothing(): void
    {
        $this->resolveSymbols(1, 3, 15);

        $this->call('_CoinSave_8c049cec');
    }

    public function test_saves_new_coins_with_interrupts_masked(): void
    {
        $this->resolveSymbols(0, 3, 0);

        $this->call('_CoinSave_8c049cec');

        $this->shouldCall('_FUN_8c048222')->andReturn(0);
        $this->shouldCall('_FUN_8c049b22');
        $this->shouldWriteLong($this->addressOf('_var_newCoins_8c2620fc'), 0);
        $this->shouldWriteLong($this->addressOf('_var_clockFrame_8c2535fc'), 1);
    }

    public function test_busy_keeps_the_coins(): void
    {
        $this->resolveSymbols(0, 3, 0);

        $this->call('_CoinSave_8c049cec');

        $this->shouldCall('_FUN_8c048222')->andReturn(1);
        $this->shouldWriteLong($this->addressOf('_var_clockFrame_8c2535fc'), 1);
    }

    public function test_every_16th_frame_updates_the_clock(): void
    {
        $this->resolveSymbols(0, 0, 15);

        $this->call('_CoinSave_8c049cec');

        $this->shouldWriteLong($this->addressOf('_var_clockFrame_8c2535fc'), 16);
        $this->shouldCall('_FUN_8c048222')->andReturn(0);
        $this->shouldCall('_FUN_8c049afe');
    }

    public function test_busy_retries_the_clock_next_frame(): void
    {
        $this->resolveSymbols(0, 0, 31);

        $this->call('_CoinSave_8c049cec');

        $this->shouldWriteLong($this->addressOf('_var_clockFrame_8c2535fc'), 32);
        $this->shouldCall('_FUN_8c048222')->andReturn(1);
        $this->shouldWriteLong($this->addressOf('_var_clockFrame_8c2535fc'), 15);
    }
};
