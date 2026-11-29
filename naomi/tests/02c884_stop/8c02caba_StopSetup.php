<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_NO_EVENT_STOPS: no event scan, so story events force no
 * stop. NAOMI_CHANGE_STOP_SETUP_SCHEDULE: the run clock starts 0x1c2 before
 * the course schedule's entry for the previous stop segment, and the schedule
 * time is entry 1, practice mode or not. The extra picks index the table
 * from its start (Rev A's REV_A_FIX_STOP_SETUP_SEGMENT_REREAD).
 */
return new class extends TestCase {
    const PLAY_MODE_NORMAL = 0;
    const PLAY_MODE_PRACTICE = 1;
    const PLAY_MODE_DEMO = 2;

    private function resolveSymbols(): void
    {
        $this->setSize('_var_currentCourseConfig_8c18ad18', 4);
        $this->setSize('_var_playMode_8c1bb8d0', 4);
        $this->setSize('_var_activeTrafficPreset_8c227e14', 4);
        $this->setSize('_var_activePedPreset_8c22822c', 4);
        $this->setSize('_var_progress_8c1ba1cc', 0xd2);
        $this->setSize('_var_runState_8c2285c4', 0x9c);

        $this->setSize('_AsqGetRandomInRangeA_8c012178', 4);
        $this->setSize('_ReplayMenuResetDemoCursor_8c016770', 4);
    }

    // CourseSegment is 0x2c bytes; only type_0x00 (offset 0) is read here.
    private function allocSegments(array $types): int
    {
        $base = $this->alloc(0x2c * count($types));
        foreach ($types as $i => $type) {
            $this->initUint16($base + $i * 0x2c, $type);
        }
        return $base;
    }

    private function allocConfig(int $segments, array $schedule): void
    {
        $times = $this->alloc(4 * count($schedule));
        foreach ($schedule as $i => $time) {
            $this->initUint32($times + $i * 4, $time);
        }
        $config = $this->alloc(0x1c);
        $this->initUint32($config + 0x08, $segments);
        $this->initUint32($config + 0x0c, $times); // ukn_0x0c
        $this->initUint32($config + 0x14, 1); // randomStopCountMin
        $this->initUint32($config + 0x18, 2); // randomStopCountMax
        $this->initUint32($this->addressOf('_var_currentCourseConfig_8c18ad18'), $config);
    }

    private function shouldClearStopFlags(): int
    {
        $flags = $this->addressOf('_var_segmentHasStop_8c2286a4');
        for ($i = 0; $i < 96; $i += 4) {
            $this->shouldWriteLong($flags + $i, 0);
        }
        return $flags;
    }

    private function shouldPrimeStops(int $start): void
    {
        $this->shouldWriteLongTo('_var_nextStopSegment_8c228710', $start);
        $this->shouldWriteLongTo('_var_prevStopSegment_8c22870c', $start - 1);

        $this->shouldCall('_resetStopState_8c02c884');
        $this->shouldCall('_pickWaitingPassengers_8c02c8ae');
        $this->shouldCall('_StopAdvance_8c02ccc6');
        $this->shouldCall('_advanceStopSegment_8c02ccae');
    }

    public function test_forcedStopMeetsTargetWithoutEventScan(): void
    {
        $this->resolveSymbols();

        // segments: [0]=forced (type 2), then terminator
        $this->allocConfig($this->allocSegments([2, 0]), [1000, 2000, 3000, 4000]);
        $this->initUint32($this->addressOf('_var_startStopIndex_8c228704'), 3);
        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), self::PLAY_MODE_NORMAL);
        $this->initUint8($this->addressOf('_var_progress_8c1ba1cc') + 0xc4, 0);

        $this->call('_StopSetup_8c02caba')->with();

        $flags = $this->shouldClearStopFlags();
        $this->shouldWriteLong($flags + 0, 1);

        // target = 0 + 1 = 1; extraStopCount = 1 - 1 = 0.
        $this->shouldCall('_AsqGetRandomInRangeA_8c012178')->with(1)->andReturn(0);

        $this->shouldCall('_ReplayMenuResetDemoCursor_8c016770');
        $this->shouldWriteLongTo('_var_activeTrafficPreset_8c227e14', 0);
        $this->shouldWriteLongTo('_var_activePedPreset_8c22822c', 0);

        $this->shouldPrimeStops(3);

        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x10, 200);
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x0c, 200);

        // advanceStopSegment is mocked, so the previous stop segment is still 2.
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x18, 3000 - 0x1c2);
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x14, 2000);
    }

    public function test_practiceModeTakesTheScheduleToo(): void
    {
        $this->resolveSymbols();

        // segments: [0]=normal(1), [1]=excluded(3), then terminator
        $this->allocConfig($this->allocSegments([1, 3, 0]), [500, 600, 700]);
        $this->initUint32($this->addressOf('_var_startStopIndex_8c228704'), 1);
        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), self::PLAY_MODE_PRACTICE);
        $this->initUint8($this->addressOf('_var_progress_8c1ba1cc') + 0xc4, 0);

        $this->call('_StopSetup_8c02caba')->with();

        $flags = $this->shouldClearStopFlags();

        // target = 0 + 1 = 1; extraStopCount = 1 - 0 = 1.
        $this->shouldCall('_AsqGetRandomInRangeA_8c012178')->with(1)->andReturn(0);

        // Segment 1 is type 3: reroll. Segment 0 takes the stop.
        $this->shouldCall('_AsqGetRandomInRangeA_8c012178')->with(2)->andReturn(1);
        $this->shouldCall('_AsqGetRandomInRangeA_8c012178')->with(2)->andReturn(0);
        $this->shouldWriteLong($flags + 0, 1);

        $this->shouldCall('_ReplayMenuResetDemoCursor_8c016770');
        $this->shouldWriteLongTo('_var_activeTrafficPreset_8c227e14', 0);
        $this->shouldWriteLongTo('_var_activePedPreset_8c22822c', 0);

        $this->shouldPrimeStops(1);

        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x10, 100);
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x0c, 100);

        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x18, 500 - 0x1c2);
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x14, 600);
    }

    public function test_demoModeKeepsThePresets(): void
    {
        $this->resolveSymbols();

        $this->allocConfig($this->allocSegments([2, 0]), [40, 50, 60]);
        $this->initUint32($this->addressOf('_var_startStopIndex_8c228704'), 3);
        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), self::PLAY_MODE_DEMO);
        $this->initUint8($this->addressOf('_var_progress_8c1ba1cc') + 0xc4, 1);

        $this->call('_StopSetup_8c02caba')->with();

        $flags = $this->shouldClearStopFlags();
        $this->shouldWriteLong($flags + 0, 1);

        $this->shouldCall('_AsqGetRandomInRangeA_8c012178')->with(1)->andReturn(0);

        $this->shouldCall('_ReplayMenuResetDemoCursor_8c016770');

        $this->shouldPrimeStops(3);

        // difficulty_0xc4 >= 1 -> 100
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x10, 100);
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x0c, 100);

        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x18, 60 - 0x1c2);
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x14, 50);
    }
};
