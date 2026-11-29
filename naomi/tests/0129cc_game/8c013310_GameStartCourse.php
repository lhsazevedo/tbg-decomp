<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_COURSE_START_MANUAL_DRIVE: a course starts in manual drive
 * mode, whatever the saved setting.
 */
return new class extends TestCase {
    public function test_starts_in_manual_drive_mode(): void
    {
        $this->setSize('_var_progress_8c1ba1cc', 0xc8);
        $this->setSize('_var_currentCourse_8c1bb868', 0x50);

        $progress = $this->addressOf('_var_progress_8c1ba1cc');
        $this->initUint8($progress + 0xc5, 1);
        $this->initUint8($progress + 0xc6, 3);
        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), 0);

        $this->call('_GameStartCourse_8c013310')->with(7);

        $this->shouldWriteLong($this->addressOf('_var_currentCourse_8c1bb868'), 7);
        $this->shouldWriteTo('_var_startStopIndex_8c228704', 0);
        $this->shouldWriteTo('_var_driveMode_8c1bb8c8', 0);
        $this->shouldCall('_AsqGetRandomA_8c012166')->andReturn(0xcafe0001);
        $this->shouldWriteTo('_var_seed_8c157a64', 0xcafe0001);
        // njRandomSeed
        $this->shouldCall('_srand')->with(0xcafe0001);
        $this->shouldCall('_AsqSetSeedA_8c012160')->with(0xcafe0001);
        $this->shouldCall('_AsqSetSeedB_8c0121a2')->with(0xcafe0001);
        $this->shouldCall('_AsqApplyButtonConfig_8c0121e8');
        $this->shouldWriteTo('_var_savedCameraMode_8c227da0', 3);
        $this->shouldWriteTo('_var_savedCameraCueState_8c227da8', 0);
        $this->shouldCall('_RouteInstallLoad_8c0144fc');
    }
};
