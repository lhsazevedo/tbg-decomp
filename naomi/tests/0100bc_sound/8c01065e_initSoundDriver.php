<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_SOUND_LOADS_OWN_FILES: the driver comes from manatee.drv.
return new class extends TestCase {
    public function test_loads_the_driver_file()
    {
        $this->call('_initSoundDriver_8c01065e');

        $this->shouldCall('_sdLibInit')->with(0, 0, 0);
        $this->shouldCall('_sdMemBlkSetTransferMode')->with(1);
        $this->shouldCall('_loadSoundFile_8c0215d2')->with('manatee.drv', 0);
    }
};
