<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_ARCADE_RUN_END_SCREEN: a run that loses its points sets no
 * fade callback, and phase 4 then shows results' run end screen; the task
 * uninstalls itself (it takes its Task). NAOMI_CHANGE_RELINE_BUS: phases 6
 * and 7 fade out to onFadeReline. NAOMI_CHANGE_NO_PAD_VIB_PORT: the vibration
 * stop is unconditional. NAOMI_CHANGE_CABINET_VIB_PLAYER: wall hits play game's
 * patterns. NAOMI_CHANGE_ARCADE_PENALTIES: the deltas.
 */
return new class extends TestCase {
    private function resolveSymbols(): int
    {
        $base = $this->addressOf('_var_runState_8c2285c4');

        $this->setSize('_var_busState_8c1bb9d0', 0x400);
        $this->setSize('_var_messageBoxActive_8c22847c', 4);
        $this->setSize('_var_playMode_8c1bb8d0', 4);
        $this->setSize('_var_fadeCompleteCallback_8c22656c', 4);
        $this->setSize('_init_adxPlaying_8c03bd80', 4);
        $this->setSize('_var_vibport_8c1ba354', 4);
        $this->setSize('_var_fadeRequest_8c226564', 4);
        $this->setSize('_var_relineMode_8c1d8d1c', 4);
        $this->setSize('_CabinetVibStart_8c0242f4', 4);

        return $base;
    }

    private function initFloat(int $address, float $value): void
    {
        $raw = unpack('L', pack('f', $value))[1];
        $this->initUint32($address, $raw);
    }

    private function baselineMsgQueue(): void
    {
        $q = $this->addressOf('_var_driveMsgQueue_8c228564');
        for ($i = 0; $i < 4; $i++) {
            $this->initUint32($q + $i * 0x18 + 0x14, 0); // holdFrames = 0 -> ticker no-op
        }
    }

    public function test_phase_0_is_idle_and_only_ticks_message_queue(): void
    {
        $base = $this->resolveSymbols();
        $this->baselineMsgQueue();
        $this->initUint32($base + 0x00, 0); // phase 0

        $this->call('_runPhaseTask_8c02c072')->with($this->alloc(0x20));

        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_driveMsgDraw_8c02b388'), 0);
    }

    public function test_phase_2_active_driving_ticks_offense_graders(): void
    {
        $base = $this->resolveSymbols();
        $this->baselineMsgQueue();
        $this->initUint32($base + 0x00, 2); // phase 2

        $busState = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initFloat($busState + 0x27c, 0.0); // speed
        $this->initUint32($busState + 0x368, 0);
        $this->initUint32($busState + 0x34c, 0);
        $this->initUint32($busState + 0x36c, 0x80); // skip the steering-angle offense-code branch
        $this->initUint32($busState + 0x358, 0);
        $this->initUint32($busState + 0x374, 1); // != junctionARoadFlags2_0x358 alias -> skip the lane-alias re-latch
        $this->initUint32($busState + 0x390, 0);

        $this->initUint32($base + 0x6c, 0); // var_runState_8c2285c4.lane_0x6c
        $this->initUint32($base + 0x70, 0); // var_runState_8c2285c4.laneFlags_0x70

        $this->initUint32($this->addressOf('_var_wallHitBits_8c228660'), 0); // no bump flags -> no vibration
        $this->initUint32($this->addressOf('_var_cooldownCollision_8c228690'), 5); // cooldowns all still active -> no graders fire
        $this->initUint32($this->addressOf('_var_cooldownOffCourse_8c228694'), 5);
        $this->initUint32($this->addressOf('_var_cooldownSignal_8c228698'), 5);
        $this->initUint32($this->addressOf('_var_cooldownLane_8c22869c'), 5);
        $this->initUint32($this->addressOf('_var_cooldownIntersection_8c2286a0'), 5);

        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x0c, 50); // still > 0 -> stays in phase 2

        $this->call('_runPhaseTask_8c02c072')->with($this->alloc(0x20));

        $this->shouldWriteFloat($this->addressOf('_var_frameSpeed_8c22866c'), 0.0);
        $this->shouldWriteLong($this->addressOf('_var_offCourseBits_8c228680'), 0);
        $this->shouldWriteLong($this->addressOf('_var_headingVsRoad_8c22868c'), 0); // junctionBAttr1_0x36c high bit set -> skip grading
        $this->shouldWriteLong($this->addressOf('_var_prevLane_8c228684'), 0); // var_runState_8c2285c4.lane_0x6c
        $this->shouldWriteLong($this->addressOf('_var_prevLaneFlags_8c228688'), 0); // var_runState_8c2285c4.laneFlags_0x70
        $this->shouldWriteLong($this->addressOf('_var_laneA_8c228674'), 0);
        $this->shouldWriteLong($this->addressOf('_var_laneB_8c228678'), 1);
        $this->shouldWriteLong($this->addressOf('_var_laneC_8c22867c'), 0);

        // Same-object callees: mock rather than let them really execute
        // (their own dependencies aren't set up in this test).
        $this->shouldCall('_handleBump_8c02b6d4')->andReturn(0);
        $this->shouldCall('_gradeOffCourseSevere_8c02b864')->andReturn(0);
        $this->shouldWriteLong($this->addressOf('_var_cooldownCollision_8c228690'), 4);
        $this->shouldCall('_gradeFrame_8c02bcd8')->andReturn(0);

        $this->shouldWriteLong($base + 0x74, 0); // var_runState_8c2285c4.prevJunctionARoadFlags_0x74
        $this->shouldWriteLong($base + 0x78, 0); // var_runState_8c2285c4.prevJunctionBRoadFlags_0x78

        // var_runState_8c2285c4.driverPoints_0x0c stays > 0 here, so the phase-4 handoff
        // (and its SndStartAdxFadeOut pair) does NOT fire -- goes straight
        // to the tail's message-queue tick and fade-command push.
        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_driveMsgDraw_8c02b388'), 0);
    }

    public function test_phase_3_end_of_stop_grades_arrival_and_starts_fadeout(): void
    {
        $base = $this->resolveSymbols();
        $this->baselineMsgQueue();
        $this->initUint32($base + 0x00, 3); // phase 3
        $this->initUint32($base + 0x24, 0); // var_runState_8c2285c4.stopArrivalGrade_0x24

        $this->setSize('_var_nextStopSegment_8c228710', 4);
        $this->setSize('_var_nextStopHeading_8c228714', 4);
        $this->setSize('_var_driveMode_8c1bb8c8', 4);
        $this->initUint32($this->addressOf('_var_driveMode_8c1bb8c8'), 0);

        // var_nextStopHeading_8c228714 is the upcoming stop's heading angle, not the segment
        // index var_nextStopSegment_8c228710 -- set them apart so a test
        // reading the wrong symbol fails.
        $this->initUint32($this->addressOf('_var_nextStopSegment_8c228710'), 0);
        $this->initUint32($this->addressOf('_var_nextStopHeading_8c228714'), 0x1000);

        $busState = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initUint32($busState + 0x250, 0); // heading_0x250
        $this->initUint32($busState + 0x25c, 1); // skip the -8 stop-precision adjust
        $this->initUint32($base + 0x58, 0x3c); // var_runState_8c2285c4.signalHeldFrames_0x58

        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), 1);
        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x0c, 0); // skip GradeRunComplete_8c02c586 gate

        $this->call('_runPhaseTask_8c02c072')->with($this->alloc(0x20));

        // diff = var_nextStopHeading_8c228714(0x1000) - heading_0x250(0) = 0x1000, inside
        // (0x71c, 0xf8e3) -> heading-mismatch penalty fires.
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x1b, -10 & 0xffffffff);

        $this->shouldWriteLong($base + 0x00, 4);
        $this->shouldWriteLong($base + 0x08, 0x1e);
        $this->shouldWriteLong($this->addressOf('_var_messageBoxActive_8c22847c'), 1);
        // No points left: the drive ends as in phase 2, with no callback.
        $this->shouldWriteLong($busState + 0x2b4, 4);
        $this->shouldWriteLong($base + 0x00, 4);
        $this->shouldWriteLong($base + 0x08, 0x1e);
        $this->shouldWriteLong($this->addressOf('_var_messageBoxActive_8c22847c'), 1);

        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(0);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(1);

        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_driveMsgDraw_8c02b388'), 0);
    }

    public function test_phase_3_with_points_left_ends_the_stop(): void
    {
        $base = $this->resolveSymbols();
        $this->baselineMsgQueue();
        $this->initUint32($base + 0x00, 3); // phase 3
        $this->initUint32($base + 0x24, 1); // var_runState_8c2285c4.stopArrivalGrade_0x24
        $this->initUint32($base + 0x0c, 50); // driverPoints_0x0c

        $this->call('_runPhaseTask_8c02c072')->with($this->alloc(0x20));

        $this->shouldCall('_adjustPoints_8c02b464')->with(0x1c, -10 & 0xffffffff);
        $this->shouldWriteLong($base + 0x00, 4);
        $this->shouldWriteLong($base + 0x08, 0x1e);
        $this->shouldWriteLong($this->addressOf('_var_messageBoxActive_8c22847c'), 1);
        $this->shouldWriteLongTo('_var_fadeCompleteCallback_8c22656c', $this->addressOf('_onFadeStopEnded_8c02c624'));
        $this->shouldCall('_GradeRunComplete_8c02c586')->andReturn(1);
        $this->shouldWriteLong($base + 0x04, 1);

        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(0);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(1);

        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_driveMsgDraw_8c02b388'), 0);
    }

    public function test_phase_2_wall_hit_vibrates_and_out_of_points_ends_without_callback(): void
    {
        $base = $this->resolveSymbols();
        $this->baselineMsgQueue();
        $this->initUint32($base + 0x00, 2); // phase 2

        $busState = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initFloat($busState + 0x27c, 0.0);
        $this->initUint32($busState + 0x368, 0);
        $this->initUint32($busState + 0x34c, 0);
        $this->initUint32($busState + 0x36c, 0x80);
        $this->initUint32($busState + 0x358, 0);
        $this->initUint32($busState + 0x374, 1);
        $this->initUint32($busState + 0x390, 0);
        $this->initUint32($base + 0x6c, 0);
        $this->initUint32($base + 0x70, 0);

        $this->initUint32($this->addressOf('_var_wallHitBits_8c228660'), 6);
        $this->initUint32($this->addressOf('_var_cooldownCollision_8c228690'), 5);
        $this->initUint32($base + 0x0c, 0); // driverPoints_0x0c: out

        $this->call('_runPhaseTask_8c02c072')->with($this->alloc(0x20));

        $this->shouldWriteFloat($this->addressOf('_var_frameSpeed_8c22866c'), 0.0);
        $this->shouldWriteLong($this->addressOf('_var_offCourseBits_8c228680'), 0);
        $this->shouldWriteLong($this->addressOf('_var_headingVsRoad_8c22868c'), 0);
        $this->shouldWriteLong($this->addressOf('_var_prevLane_8c228684'), 0);
        $this->shouldWriteLong($this->addressOf('_var_prevLaneFlags_8c228688'), 0);
        $this->shouldWriteLong($this->addressOf('_var_laneA_8c228674'), 0);
        $this->shouldWriteLong($this->addressOf('_var_laneB_8c228678'), 1);
        $this->shouldWriteLong($this->addressOf('_var_laneC_8c22867c'), 0);
        $this->shouldCall('_handleBump_8c02b6d4');
        $this->shouldCall('_CabinetVibStart_8c0242f4')->with(5);
        $this->shouldCall('_gradeOffCourseSevere_8c02b864');
        $this->shouldWriteLong($this->addressOf('_var_cooldownCollision_8c228690'), 4);
        $this->shouldCall('_gradeFrame_8c02bcd8');
        $this->shouldWriteLong($base + 0x74, 0);
        $this->shouldWriteLong($base + 0x78, 0);

        $this->shouldWriteLong($busState + 0x2b4, 4);
        $this->shouldWriteLong($base + 0x00, 4);
        $this->shouldWriteLong($base + 0x08, 0x1e);
        $this->shouldWriteLong($this->addressOf('_var_messageBoxActive_8c22847c'), 1);
        $this->shouldWriteLongTo('_var_fadeCompleteCallback_8c22656c', 0xffffffff);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(0);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(1);

        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_driveMsgDraw_8c02b388'), 0);
    }

    private function phase4Expired(int $base, int $callback): int
    {
        $this->baselineMsgQueue();
        $task = $this->alloc(0x20);
        $this->initUint32($base + 0x00, 4);
        $this->initUint32($base + 0x08, 0);
        $this->initUint32($this->addressOf('_init_adxPlaying_8c03bd80'), 0);
        $this->initUint32($this->addressOf('_var_vibport_8c1ba354'), -1 & 0xffffffff);
        $this->initUint32($this->addressOf('_var_fadeCompleteCallback_8c22656c'), $callback);

        $this->call('_runPhaseTask_8c02c072')->with($task);

        $this->shouldWriteLong($base + 0x08, -1 & 0xffffffff);
        $this->shouldCall('_sdMidiStopAll');
        $this->shouldCall('_pdVibMxStop')->with(-1 & 0xffffffff);
        $this->shouldWriteLong($base + 0x00, 5);
        $this->shouldWriteLongTo('_var_fadeRequest_8c226564', 2);
        $this->shouldCall('_TaskUninstall_8c014b66')->with($task);
        $this->shouldCall('_BusCameraSaveState_8c024b4c');

        return $task;
    }

    public function test_phase_4_without_callback_shows_the_end_screen(): void
    {
        $base = $this->resolveSymbols();
        $this->phase4Expired($base, 0xffffffff);

        $this->shouldCall('_ResultsShowRunEndScreen_8c034580')->with(0);
        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_driveMsgDraw_8c02b388'), 0);
    }

    public function test_phase_4_with_callback_leaves_it_to_the_fade(): void
    {
        $base = $this->resolveSymbols();
        $this->phase4Expired($base, $this->addressOf('_onFadeStopEnded_8c02c624'));

        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_driveMsgDraw_8c02b388'), 0);
    }

    public function test_phase_6_starts_the_reline_fade(): void
    {
        $base = $this->resolveSymbols();
        $this->baselineMsgQueue();
        $this->initUint32($base + 0x00, 6);

        $this->call('_runPhaseTask_8c02c072')->with($this->alloc(0x20));

        $this->shouldWriteLong($this->addressOf('_var_busState_8c1bb9d0') + 0x2b4, 4);
        $this->shouldWriteLong($base + 0x00, 7);
        $this->shouldWriteLong($base + 0x08, 0x1e);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(0);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(1);

        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_driveMsgDraw_8c02b388'), 0);
    }

    public function test_phase_7_holding_fades_the_adx(): void
    {
        $base = $this->resolveSymbols();
        $this->baselineMsgQueue();
        $this->initUint32($base + 0x00, 7);
        $this->initUint32($base + 0x08, 5);

        $this->call('_runPhaseTask_8c02c072')->with($this->alloc(0x20));

        $this->shouldWriteLong($base + 0x08, 4);
        $this->shouldCall('_SndUpdateAdxVolFade_8c010a40');

        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_driveMsgDraw_8c02b388'), 0);
    }

    public function test_phase_7_expired_relines(): void
    {
        $base = $this->resolveSymbols();
        $this->baselineMsgQueue();
        $task = $this->alloc(0x20);
        $this->initUint32($base + 0x00, 7);
        $this->initUint32($base + 0x08, 0);
        $this->initUint32($this->addressOf('_init_adxPlaying_8c03bd80'), 0);
        $this->initUint32($this->addressOf('_var_vibport_8c1ba354'), 1);

        $this->call('_runPhaseTask_8c02c072')->with($task);

        $this->shouldWriteLong($base + 0x08, -1 & 0xffffffff);
        $this->shouldCall('_sdMidiStopAll');
        $this->shouldCall('_pdVibMxStop')->with(1);
        $this->shouldWriteLong($base + 0x00, 5);
        $this->shouldWriteLongTo('_var_fadeRequest_8c226564', 2);
        $this->shouldCall('_TaskUninstall_8c014b66')->with($task);
        $this->shouldWriteLongTo('_var_relineMode_8c1d8d1c', 1);
        $this->shouldWriteLongTo('_var_fadeCompleteCallback_8c22656c', $this->addressOf('_onFadeReline_8c044114'));
    }
};
