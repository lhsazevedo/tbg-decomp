<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_REVERSE_BEEP
return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_sdMidiStop', 4);
        $this->setSize('_var_midiHandles_8c0fcd28', 0x20);
        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28') + 8, 0x12345678);
    }

    public function test_stops_the_loop_when_on(): void
    {
        $this->resolveSymbols();
        $state = $this->addressOf('_var_driveCueState_8c2264b8');
        $this->initUint32($state + 0x1c, 1);

        $this->call('_DriveCueStopReverseBeep_8c0370c8');

        $this->shouldCall('_sdMidiStop')->with(0x12345678);
        $this->shouldWriteLong($state + 0x1c, 0);
    }

    public function test_only_clears_when_off(): void
    {
        $this->resolveSymbols();
        $state = $this->addressOf('_var_driveCueState_8c2264b8');
        $this->initUint32($state + 0x1c, 0);

        $this->call('_DriveCueStopReverseBeep_8c0370c8');

        $this->shouldWriteLong($state + 0x1c, 0);
    }
};
