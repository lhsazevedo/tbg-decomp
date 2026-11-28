<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_VOICE_AFS_ONLY: one partition.
return new class extends TestCase {
    public function test_loads_voice_afs_only()
    {
        $this->call('_loadAdxPartitions_8c01057a');

        $this->shouldCall('_ADXF_LoadPartition')
            ->with(0, 'voice.afs', $this->addressOf('_var_adxfWork_8c156efc'), 0x32);
        $this->shouldCall('_ADXF_GetPtinfoSize')->with(0)->andReturn(112);
    }
};
