<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_MIDI_VOL_STEPS: steps of 14, up to 127.
return new class extends TestCase {
    public function test_step_3()
    {
        $this->setsVolume(3, 42);
    }

    public function test_step_9_is_full()
    {
        $this->setsVolume(9, 127);
    }

    private function setsVolume(int $volNo, int $vol): void
    {
        for ($i = 0; $i < 8; $i++) {
            $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28') + $i * 4, 0xcafe0000 + $i);
        }

        $this->call('_SndSetMidiVol_8c0109f4')->with($volNo);

        $this->shouldCall('__quick_evn_mvn')->do(function () {
            $src = $this->registers[2];
            $dst = $this->registers[1];
            $len = $this->registers[0];
            for ($i = 0; $i < $len->value; $i++) {
                $this->memory->writeUInt8($dst->value + $i, $this->readUInt8($src->value + $i));
            }
        });
        $this->shouldWriteLong($this->addressOf('_init_midiVol_8c03bd90'), $vol);
        for ($i = 0; $i < 8; $i++) {
            $this->shouldCall('_sdMidiSetVol')->with(0xcafe0000 + $i, $vol - 127, 0);
        }
        $this->shouldCall('_initEngineVol_8c0100bc');
    }
};
