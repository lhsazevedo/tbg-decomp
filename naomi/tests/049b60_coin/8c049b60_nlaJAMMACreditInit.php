<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_clears_the_bits_and_the_pulses(): void
    {
        $pulses = $this->addressOf('_meterCount');

        $this->call('_nlaJAMMACreditInit');

        $this->shouldWriteLong($this->addressOf('_nlaCoinSwitch1'), 0);
        $this->shouldWriteLong($this->addressOf('_nlaCoinSwitch2'), 0);
        for ($i = 0; $i < 4; $i++) {
            $this->shouldWriteLong($pulses + $i * 4, 0);
        }
    }
};
