<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_ATTRACT_GUIDE: the attract demo installs the guide instead of
 * attractDemoTask, the tour and the demo player. NAOMI_CHANGE_RELINE_BUS: in
 * reline mode the drive also calls grading's GradeRestoreReline_8c044042.
 * NAOMI_CHANGE_HUD_OVERLAY: the first segment of a day course, outside the
 * attract demo, installs the HUD overlay.
 */
return new class extends TestCase {
    public function test_practice_in_reline_mode_on_a_day_course_start(): void
    {
        $this->setup(playMode: 1, isAttractDemo: 0, relineMode: 1, segment: 0, timeOfDay: 0);

        $this->call('_GameEnterDrive_8c01306e');

        $this->shouldSetUp();
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'), $this->addressOf('_pauseTask_8c012cbc'), 0xffffe4, 0xffffe8, 0
        );
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba5e8'), $this->addressOf('_ReplayMenuDemoRecordTask_8c01677e'), 0xffffe4, 0xffffe8, 0
        );
        $this->shouldInstallTheDrive(routeArrows: true);
        $this->shouldCall('_GradeRestoreReline_8c044042');
        $this->shouldCall('_HudInstallOverlay_8c036d0e')->with(1);
    }

    public function test_vmu_replay_of_a_night_course(): void
    {
        $this->setup(playMode: 2, isAttractDemo: 0, relineMode: 0, segment: 0, timeOfDay: 1);

        $this->call('_GameEnterDrive_8c01306e');

        $this->shouldSetUp();
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'), $this->addressOf('_pauseToggleTask_8c012d06'), 0xffffe4, 0xffffe8, 0
        );
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba5e8'), $this->addressOf('_ReplayMenuDemoPlayTask_8c016bf4'), 0xffffe4, 0xffffe8, 0
        );
        $this->shouldCall('_CinematicStartTour_8c025af4');
        $this->shouldInstallTheDrive(routeArrows: false);
    }

    public function test_attract_demo_installs_the_guide(): void
    {
        $this->setup(playMode: 2, isAttractDemo: 1, relineMode: 0, segment: 0, timeOfDay: 0);

        $this->call('_GameEnterDrive_8c01306e');

        $this->shouldSetUp();
        $this->shouldCall('_AttractInstallGuide_8c028bd0');
        $this->shouldInstallTheDrive(routeArrows: false);
    }

    private function setup(int $playMode, int $isAttractDemo, int $relineMode, int $segment, int $timeOfDay): void
    {
        $this->setSize('_var_tasks_8c1ba3c8', 4);
        $this->setSize('_var_tasks_8c1ba5e8', 4);

        $view = $this->alloc(0x14);
        $this->initUint8($view + 0x08, 0x10);
        $this->initUint8($view + 0x09, 0x20);
        $this->initUint8($view + 0x0a, 0x30);
        $this->initUint8($view + 0x0b, 0x40);
        $this->initUint32($view + 0x0c, unpack('L', pack('f', 42.0))[1]);
        $this->initUint32($view + 0x10, unpack('L', pack('f', 43.0))[1]);
        $this->initUint32($this->addressOf('_var_viewParams_8c18ad28'), $view);

        $config = $this->alloc(0x08);
        $this->initUint32($config + 0x04, $timeOfDay);
        $this->initUint32($this->addressOf('_var_currentCourseConfig_8c18ad18'), $config);

        $this->initUint32($this->addressOf('_var_seed_8c157a64'), 0xcafe0001);
        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), $playMode);
        $this->initUint32($this->addressOf('_var_isAttractDemo_8c1bb8d4'), $isAttractDemo);
        $this->initUint32($this->addressOf('_var_relineMode_8c1d8d1c'), $relineMode);
        $this->initUint32($this->addressOf('_var_currentSegment_8c228708'), $segment);
        $this->initUint32($this->addressOf('_var_route_8c18ad1c'), 1);

        $this->installedTask = $this->alloc(0x0c);
        $this->initUint32(0xffffe4, $this->installedTask);
    }

    private int $installedTask;

    private function shouldSetUp(): void
    {
        $this->shouldCall('_njInitMatrix')->with($this->addressOf('_var_matrix_8c2f8ca0'), 16, 0);
        $this->shouldCall('_njSetBackColor')->with(0, 0, 0);
        $this->shouldCall('_njSetFogColor')->with(0x40302010);
        $this->shouldCall('_njGenerateFogTable3')->with($this->addressOf('_var_fogTable_8c18aaf8'), 42.0, 43.0);
        $this->shouldCall('_njFogEnable');
        $this->shouldCall('_njSetCheapShadowMode')->with(0x80);
        $this->shouldCall('_njSetFogTable')->with($this->addressOf('_var_fogTable_8c18aaf8'));

        $this->shouldCall('_TaskInitGroup_8c014a9c')->with($this->addressOf('_var_tasks_8c1ba5e8'), 0x10);
        $this->shouldCall('_TaskInitGroup_8c014a9c')->with($this->addressOf('_var_tasks_8c1ba808'), 0x20);
        $this->shouldCall('_TaskInitGroup_8c014a9c')->with($this->addressOf('_var_tasks_8c1bac28'), 0x40);
        $this->shouldCall('_TaskInitGroup_8c014a9c')->with($this->addressOf('_var_tasks_8c1bb448'), 0x20);

        // njRandomSeed
        $this->shouldCall('_srand')->with(0xcafe0001);
        $this->shouldCall('_AsqSetSeedA_8c012160')->with(0xcafe0001);
        $this->shouldCall('_AsqSetSeedB_8c0121a2')->with(0xcafe0001);

        $this->shouldCall('_InputInstall_8c0128cc')->with(1);
    }

    private function shouldInstallTheDrive(bool $routeArrows): void
    {
        $this->shouldWriteTo('_var_pauseActive_8c1bb8cc', 0);
        $this->shouldWriteTo('_var_messageBoxActive_8c22847c', 0);

        $this->shouldCall('_BusInitStart_8c023610');
        $this->shouldCall('_SignalInit_8c02845a');
        if ($routeArrows) {
            $this->shouldCall('_RouteArrowsInstall_8c029920');
        }
        $this->shouldCall('_PedestriansInstallGroups_8c0296d6');
        $this->shouldCall('_TrafficInit_8c02769e');
        $this->shouldCall('_TileDrawInstall_8c0222dc');
        $this->shouldCall('_SceneObjectsInstall_8c02a6ac');
        $this->shouldCall('_GradeInstall_8c02c46a');
        $this->shouldCall('_HudInstall_8c02018c');
        $this->shouldCall('_PassengerStopSceneInit_8c02d968');
        $this->shouldCall('_DriveCueInit_8c020528');

        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba5e8'), $this->addressOf('_runStartViewTask_8c012f9c'), 0xffffe4, 0xffffe8, 0
        );
        $this->shouldWrite($this->installedTask + 0x08, 0);

        $this->shouldCall('_RenderStartRunFade_8c0228a2');
    }
};
