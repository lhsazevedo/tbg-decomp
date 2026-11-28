<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_SOUND_LOADS_OWN_FILES: the tone bank comes from bus.mlt.
return new class extends TestCase {
    public function test_loads_the_bank_file_last()
    {
        $dirname = $this->allocString('\\SOUND');

        $this->call('_SndInit_8c010e18')->with($dirname);

        $this->shouldWriteLong($this->addressOf('_init_adxPlaying_8c03bd80'), 0);
        $this->shouldWriteLong($this->addressOf('_init_soundOk_8c03bd84'), 1);
        $this->shouldCall('_gdFsChangeDir')->with($dirname);
        $this->shouldCall('_memset')->with($this->addressOf('_var_adxFade_8c157a34'), 0, 20);
        $this->shouldCall('_initEngineVol_8c0100bc');
        $this->shouldWriteLong($this->addressOf('_init_adxPlaying_8c03bd80'), 0x11);
        $this->shouldCall('_initSoundDriver_8c01065e');
        $this->shouldCall('_adxInit_8c01064c');
        $this->shouldCall('_createAdxAndMidiHandles_8c01048e');
        $this->shouldCall('_loadAdxPartitions_8c01057a');
        $this->shouldCall('_loadSoundFile_8c0215d2')->with('bus.mlt', 1);
        $this->shouldWriteLong($this->addressOf('_init_adxPlaying_8c03bd80'), 0);
    }
};
