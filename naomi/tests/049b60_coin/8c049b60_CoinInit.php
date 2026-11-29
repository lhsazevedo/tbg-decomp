<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_clears_the_bits_and_the_pulses(): void
    {
        $pulses = $this->addressOf('_var_counterPulses_8c2535e4');

        $this->call('_CoinInit_8c049b60');

        $this->shouldWriteLong($this->addressOf('_var_coinBits_8c2535f4'), 0);
        $this->shouldWriteLong($this->addressOf('_var_coinBits2_8c2535f8'), 0);
        for ($i = 0; $i < 4; $i++) {
            $this->shouldWriteLong($pulses + $i * 4, 0);
        }
    }
};
