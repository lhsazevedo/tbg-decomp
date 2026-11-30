<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: bits 8-11 of the map's cue, when set, are the
// overlay's next phase; the lamps go off.
return new class extends TestCase {
    public function test_sets_the_phase(): void
    {
        $this->call('_setPhaseFromCue_8c036ace')->with(0x030305);

        $this->shouldCall('_CabinetSetLamps_8c024560')->with(0, 1);
        $this->shouldWriteLong($this->addressOf('_var_phase_8c242e2c'), 3);
    }

    public function test_no_phase_bits(): void
    {
        $this->call('_setPhaseFromCue_8c036ace')->with(0x0300ff);
    }
};
