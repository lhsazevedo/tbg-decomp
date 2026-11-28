<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_SKIP_STOP_PLAYS_BGM: the route's BGM instead of the camera
// mode. Ome's case sets no track (an uninitialized argument): left untested.
return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_TaskUninstall_8c014b66', 4);
        $this->setSize('_SndPlayAdx_8c010cd6', 4);
        $this->setSize('_var_isFading_8c226568', 4);
        $this->setSize('_var_busState_8c1bb9d0', 0x3cc);
        $this->setSize('_var_cameraCueState_8c227da4', 4);
        $this->setSize('_var_viewLayout_8c22655c', 4);
        $this->setSize('_var_route_8c18ad1c', 4);
        $this->setSize('_var_timeOfDay_8c18ad20', 4);
        $this->setSize('_var_isAttractDemo_8c1bb8d4', 4);
    }

    private function runNotFading(int $route, int $attractDemo, int $track): void
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);
        $this->initUint32($this->addressOf('_var_route_8c18ad1c'), $route);
        $this->initUint32($this->addressOf('_var_timeOfDay_8c18ad20'), 2);
        $this->initUint32($this->addressOf('_var_isAttractDemo_8c1bb8d4'), $attractDemo);

        $task = $this->alloc(0x20);
        $state = $this->alloc(4);

        $this->call('_skipStopTask_8c02d8f0')->with($task, $state);

        $this->shouldWriteLong($this->addressOf('_var_busState_8c1bb9d0') + 0x2b4, 1);
        $this->shouldWriteLongTo('_var_viewLayout_8c22655c', 0);
        $this->shouldWriteLongTo('_var_cameraCueState_8c227da4', 0);
        $this->shouldCall('_SndPlayAdx_8c010cd6')->with(0, $track);
        $this->shouldCall('_TaskUninstall_8c014b66')->with($task);
    }

    public function test_wangan_plays_time_of_day_plus_4(): void
    {
        $this->runNotFading(1, 0, 2 + 4);
    }

    public function test_shinjuku_plays_time_of_day_plus_1(): void
    {
        $this->runNotFading(0, 0, 2 + 1);
    }

    public function test_shinjuku_attract_demo_plays_track_2(): void
    {
        $this->runNotFading(0, 1, 2);
    }

    public function test_fading_does_nothing(): void
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1);

        $task = $this->alloc(0x20);
        $state = $this->alloc(4);

        $this->call('_skipStopTask_8c02d8f0')->with($task, $state);
    }
};
