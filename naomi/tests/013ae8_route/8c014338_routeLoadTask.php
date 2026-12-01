<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: the arcade screen, and a hold state that
// waits out its timer. NAOMI_CHANGE_CABINET_VIB_PLAYER, NAOMI_CHANGE_ARCADE_MAC_FILES,
// NAOMI_CHANGE_RELINE_BUS, NAOMI_CHANGE_SEGMENT_START_CARDS and
// NAOMI_CHANGE_ATTRACT_GUIDE add calls and the teardown's other handoffs.
return new class extends TestCase {
    /** State 0: start the screen, reset queues, request the course, start the first pass. */
    public function test_state0_starts_load_pass(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(0);

        $this->call('_routeLoadTask_8c014338')->with($task, 0);

        $this->shouldCall('_startLoadingScreen_8c026dca');
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldCall('_requestCourseAssets_8c014088');
        $this->shouldCall('_RouteClearLatch_8c014322');
        $this->shouldCall('_AsqProcessQueues_8c011fe0')->with(
            $this->addressOf('_AsqNop_8c011120'),
            0, 0, 0,
            $this->addressOf('_RouteSetLatch_8c014330'),
        );
        $this->shouldCall('_CabinetVibReset_8c0243a2');
        $this->shouldWriteLong($task + 0x08, 1);
    }

    /** State 1, latch clear: only the screen draws. */
    public function test_state1_waits_and_draws(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(1);

        $this->call('_routeLoadTask_8c014338')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(0);
    }

    /** State 1, latch set: unpack the entries, run the post-load setup, start the second pass, draw. */
    public function test_state1_runs_post_load(): void
    {
        $this->resolveSizes();

        $base = $this->addressOf('_var_currentCourse_8c1bb868');
        $this->initUint32($base + 0x24, 0x8cd00008);   // macCpu1_0x24
        $this->initUint32($base + 0x30, 0x8cd0000b);   // macHumG0_0x30
        $this->initUint32($base + 0x34, 0x8cd0000c);   // macHumM0_0x34

        $task = $this->makeTask(1);

        $this->call('_routeLoadTask_8c014338')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
        $this->shouldCall('_CabinetLoadMacFiles_8c024012');
        $this->shouldCall('_TileStreamInit_8c02175a');
        $this->shouldCall('_TrafficRelocatePlacementTable_8c026da4')->with(0x8cd00008);
        $this->shouldCall('_PedestriansRelocateGroupDefs_8c028de8')->with(0x8cd0000b);
        $this->shouldCall('_PedestriansRelocateGroupLists_8c028dd0')->with(0x8cd0000c);
        $this->shouldCall('_StopSetup_8c02caba');
        $this->shouldCall('_EventPickForSegment_8c02b170');
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldCall('_syncSegmentAssets_8c013f78');
        $this->shouldCall('_RouteClearLatch_8c014322');
        $this->shouldCall('_AsqProcessQueues_8c011fe0')->with(
            $this->addressOf('_AsqNop_8c011120'),
            $this->addressOf('_TileStreamLoad_8c021810'),
            $this->addressOf('_TileStreamRequestUpload_8c02190a'),
            0,
            $this->addressOf('_RouteSetLatch_8c014330'),
        );
        $this->shouldWriteLong($task + 0x08, 2);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(0);
    }

    /** State 2, latch set: advance, and still draw. */
    public function test_state2_advances_and_draws(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(2);

        $this->call('_routeLoadTask_8c014338')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
        $this->shouldWriteLong($task + 0x08, 3);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(0);
    }

    /** State 2, latch clear: keep drawing. */
    public function test_state2_waits_and_draws(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(2);

        $this->call('_routeLoadTask_8c014338')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(0);
    }

    /** State 3: advance to the hold, and draw. */
    public function test_state3_advances_and_draws(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(3);

        $this->call('_routeLoadTask_8c014338')->with($task, 0);

        $this->shouldWriteLong($task + 0x08, 4);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(0);
    }

    /** State 4: hold until the screen's timer runs out. */
    public function test_state4_holds(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(4);

        $this->call('_routeLoadTask_8c014338')->with($task, 0);

        $this->shouldCall('_loadingHoldDone_8c026b98')->andReturn(0);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(0);
    }

    public function test_state4_advances_when_the_hold_ends(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(4);

        $this->call('_routeLoadTask_8c014338')->with($task, 0);

        $this->shouldCall('_loadingHoldDone_8c026b98')->andReturn(1);
        $this->shouldWriteLong($task + 0x08, 5);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(0);
    }

    /** State 5, a run: tear down, then the segment's start card. */
    public function test_state5_run_shows_the_start_card(): void
    {
        $task = $this->runTeardown(0, 0);

        $this->shouldCall('_FUN_8c0365e4');
        $this->shouldCall('_endLoadingScreen_8c026dc0');
    }

    /** State 5, the attract demo: hand off to the drive. */
    public function test_state5_demo_enters_the_drive(): void
    {
        $this->runTeardown(1, 0);

        $this->shouldCall('_GameEnterDrive_8c01306e');
        $this->shouldCall('_InputPollDrive_8c012970');
        $this->shouldCall('_endLoadingScreen_8c026dc0');
    }

    /** State 5, the demo after the start switch went down: drop the demo instead. */
    public function test_state5_demo_started_leaves(): void
    {
        $this->runTeardown(1, 1);

        $overlay = $this->addressOf('_var_8c1d9094');
        $this->shouldCall('_RenderQueueReset_8c02239c');
        $this->shouldWriteLong($overlay, 0);
        $this->shouldCall('_ReplayMenuFreeSessionAssets_8c016182');
        $this->shouldCall('_CourseMenuFreeResourceGroup_8c0185c4')->with($overlay + 4);
        $this->shouldCall('_CabinetStartPlay_8c024976');
        $this->shouldCall('_CabinetInstallMotorSetup_8c024514');
        $this->shouldCall('_endLoadingScreen_8c026dc0');
    }

    /** Unexpected state: falls through the switch to just the screen. */
    public function test_default_state_draws(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(6);

        $this->call('_routeLoadTask_8c014338')->with($task, 0);

        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(0);
    }

    private function runTeardown(int $attractDemo, int $started): int
    {
        $this->resolveSizes();
        $this->initUint32($this->addressOf('_var_isAttractDemo_8c1bb8d4'), $attractDemo);
        $this->initUint32($this->addressOf('_var_loadingStarted_8c1d90a4'), $started);
        $task = $this->makeTask(5);

        $this->call('_routeLoadTask_8c014338')->with($task, 0);

        $this->shouldCall('_TaskUninstall_8c014b66')->with($task);
        $this->shouldCall('_AsqFreeQueues_8c011f7e');
        $this->shouldWriteLong($this->addressOf('_var_loadScreenActive_8c157a6c'), 0);
        $this->shouldWriteLong($this->addressOf('_var_hudState_8c22643c') + 0x3c, 0);

        return $task;
    }

    private function makeTask(int $state): int
    {
        $task = $this->alloc(0x20);
        for ($off = 0; $off < 0x20; $off += 4) {
            $this->initUint32($task + $off, 0);
        }
        $this->initUint32($task + 0x08, $state);

        return $task;
    }

    private function resolveSizes(): void
    {
        foreach ([
            '_var_loadScreenActive_8c157a6c' => 4,
            '_var_currentCourse_8c1bb868' => 0x54,
            '_var_isAttractDemo_8c1bb8d4' => 4,
            '_var_loadingStarted_8c1d90a4' => 4,
            '_var_8c1d9094' => 0x10,
            '_var_hudState_8c22643c' => 0x40,
            '_AsqResetQueues_8c011f6c' => 4,
            '_AsqFreeQueues_8c011f7e' => 4,
            '_AsqProcessQueues_8c011fe0' => 4,
            '_AsqNop_8c011120' => 4,
            '_InputPollDrive_8c012970' => 4,
            '_TaskUninstall_8c014b66' => 4,
            '_GameEnterDrive_8c01306e' => 4,
            '_TileStreamInit_8c02175a' => 4,
            '_TrafficRelocatePlacementTable_8c026da4' => 4,
            '_PedestriansRelocateGroupDefs_8c028de8' => 4,
            '_PedestriansRelocateGroupLists_8c028dd0' => 4,
            '_StopSetup_8c02caba' => 4,
            '_EventPickForSegment_8c02b170' => 4,
            '_TileStreamLoad_8c021810' => 4,
            '_TileStreamRequestUpload_8c02190a' => 4,
            '_CabinetVibReset_8c0243a2' => 4,
            '_CabinetLoadMacFiles_8c024012' => 4,
            '_FUN_8c0365e4' => 4,
            '_RenderQueueReset_8c02239c' => 4,
            '_ReplayMenuFreeSessionAssets_8c016182' => 4,
            '_CourseMenuFreeResourceGroup_8c0185c4' => 4,
            '_CabinetStartPlay_8c024976' => 4,
            '_CabinetInstallMotorSetup_8c024514' => 4,
        ] as $sym => $size) {
            $this->setSize($sym, $size);
        }
    }
};
