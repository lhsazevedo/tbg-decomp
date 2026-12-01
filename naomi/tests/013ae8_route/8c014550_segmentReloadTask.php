<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: the arcade screen, drawn every frame, and
// a hold state that waits out its timer. NAOMI_CHANGE_SEGMENT_START_CARDS: the
// teardown sets the segment's schedule time and, in a run, shows its start
// card. NAOMI_CHANGE_NO_INTERIOR_TEXTURE_CACHE: no interior texture to bind.
// NAOMI_CHANGE_CABINET_VIB_PLAYER: CabinetVibReset_8c0243a2 after the pass starts.
return new class extends TestCase {
    /** State 0: start the screen, arm the segment's cutscene, sync its assets, start the pass, draw. */
    public function test_state0_starts_pass(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(0);

        $this->call('_segmentReloadTask_8c014550')->with($task, 0);

        $this->shouldCall('_startLoadingScreen_8c026dca');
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
        $this->shouldCall('_CabinetVibReset_8c0243a2');
        $this->shouldWriteLong($task + 0x08, 1);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(1);
    }

    /** State 1, latch clear: only the screen draws. */
    public function test_state1_waits_and_draws(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(1);

        $this->call('_segmentReloadTask_8c014550')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(1);
    }

    /** State 1, latch set: advance, and still draw. */
    public function test_state1_advances_and_draws(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(1);

        $this->call('_segmentReloadTask_8c014550')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
        $this->shouldWriteLong($task + 0x08, 2);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(1);
    }

    /** State 2: advance to the hold, and draw. */
    public function test_state2_advances_and_draws(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(2);

        $this->call('_segmentReloadTask_8c014550')->with($task, 0);

        $this->shouldWriteLong($task + 0x08, 3);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(1);
    }

    /** State 3: hold until the screen's timer runs out. */
    public function test_state3_holds(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(3);

        $this->call('_segmentReloadTask_8c014550')->with($task, 0);

        $this->shouldCall('_loadingHoldDone_8c026b98')->andReturn(0);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(1);
    }

    public function test_state3_advances_when_the_hold_ends(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(3);

        $this->call('_segmentReloadTask_8c014550')->with($task, 0);

        $this->shouldCall('_loadingHoldDone_8c026b98')->andReturn(1);
        $this->shouldWriteLong($task + 0x08, 4);
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(1);
    }

    /** State 4, a run: the start card takes over; the screen draws once more. */
    public function test_state4_run_shows_the_start_card(): void
    {
        $this->runTeardown(0);

        $this->shouldCall('_FUN_8c0366f4');
        $this->shouldCall('_endLoadingScreen_8c026dc0');
        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(1);
    }

    /** State 4, the attract demo: hand off to the drive. */
    public function test_state4_demo_enters_the_drive(): void
    {
        $this->runTeardown(1);

        $this->shouldCall('_GameEnterDrive_8c01306e');
        $this->shouldCall('_InputPollDrive_8c012970');
    }

    /** Unexpected state: falls through the switch to just the screen. */
    public function test_default_state_draws(): void
    {
        $this->resolveSizes();
        $task = $this->makeTask(5);

        $this->call('_segmentReloadTask_8c014550')->with($task, 0);

        $this->shouldCall('_drawLoadingScreen_8c026e2c')->with(1);
    }

    /** The teardown's common head: free, then the time of the next stop's schedule. */
    private function runTeardown(int $attractDemo): void
    {
        $this->resolveSizes();
        $this->initUint32($this->addressOf('_var_isAttractDemo_8c1bb8d4'), $attractDemo);

        $schedule = $this->alloc(0x10);
        $this->initUint32($schedule + 0x0c, 1234);
        $config = $this->alloc(0x10);
        $this->initUint32($config + 0x0c, $schedule);
        $this->initUint32($this->addressOf('_var_currentCourseConfig_8c18ad18'), $config);
        $this->initUint32($this->addressOf('_var_prevStopSegment_8c22870c'), 2);

        $task = $this->makeTask(4);

        $this->call('_segmentReloadTask_8c014550')->with($task, 0);

        $this->shouldCall('_TaskUninstall_8c014b66')->with($task);
        $this->shouldCall('_AsqFreeQueues_8c011f7e');
        $this->shouldWriteLong($this->addressOf('_var_loadScreenActive_8c157a6c'), 0);
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x14, 1234);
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
            '_var_isAttractDemo_8c1bb8d4' => 4,
            '_var_prevStopSegment_8c22870c' => 4,
            '_var_runState_8c2285c4' => 0x9c,
            '_AsqResetQueues_8c011f6c' => 4,
            '_AsqFreeQueues_8c011f7e' => 4,
            '_AsqProcessQueues_8c011fe0' => 4,
            '_AsqNop_8c011120' => 4,
            '_InputPollDrive_8c012970' => 4,
            '_TaskUninstall_8c014b66' => 4,
            '_GameEnterDrive_8c01306e' => 4,
            '_EventPickForSegment_8c02b170' => 4,
            '_TileStreamLoad_8c021810' => 4,
            '_TileStreamRequestUpload_8c02190a' => 4,
            '_CabinetVibReset_8c0243a2' => 4,
            '_FUN_8c0366f4' => 4,
        ] as $sym => $size) {
            $this->setSize($sym, $size);
        }
    }
};
