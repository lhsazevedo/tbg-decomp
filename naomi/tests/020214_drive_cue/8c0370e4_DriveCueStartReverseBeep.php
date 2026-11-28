<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_REVERSE_BEEP
return new class extends TestCase {
    public function test_starts_the_loop(): void
    {
        $this->setSize('_sdMidiPlay', 4);
        $this->setSize('_var_midiHandles_8c0fcd28', 0x20);
        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28') + 8, 0x12345678);
        $state = $this->addressOf('_var_driveCueState_8c2264b8');

        $this->call('_DriveCueStartReverseBeep_8c0370e4');

        $this->shouldWriteLong($state + 0x1c, 1);
        $this->shouldCall('_sdMidiPlay')->with(0x12345678, 2, 0, 0);
    }
};
