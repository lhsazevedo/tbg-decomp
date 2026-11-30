<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $task = 0x00c0ffe0;

    private function shouldCopy(): void
    {
        $this->shouldCall('__quick_evn_mvn')->do(function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        });
    }

    private function map(int $kind, int $mode, int $course): int
    {
        foreach (['__quick_evn_mvn', '__modls', '_SndUpdateAdxVolFade_8c010a40', '_TaskUninstall_8c014b66',
            '_var_tampered_8c173ca8', '_var_gameMode_8c1bb8fc', '_var_playMode_8c1bb8d0', '_var_isAttractDemo_8c1bb8d4',
            '_GameStartCourse_8c013310', '_rand', '_syMalloc', '_var_prevStopSegment_8c22870c',
            '_CabinetRankInsert_8c02476e'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $this->initUint32($this->addressOf('_var_courseVariants_8c1d9138'), 0x02010201);
        $this->initUint32($this->addressOf('_var_courseVariants_8c1d9138') + 4, $course);
        $this->initUint32($this->addressOf('_var_prevStopSegment_8c22870c'), 6);
        $map = $this->alloc(0x24);
        $this->initUint32($map + 0x0c, $kind);
        $this->initUint32($map + 0x10, $mode);
        return $map;
    }

    private function shouldEnd(int $map, string $mode): void
    {
        $this->shouldCopy();
        $this->shouldCopy();
        $this->shouldCopy();
        $this->shouldCall('_SndUpdateAdxVolFade_8c010a40');
        $this->shouldCall($mode)->with($map)->andReturn(1);
        $this->shouldCall('_freeGroup_8c02a490')->with($map);
        $this->shouldCall('_TaskUninstall_8c014b66')->with($this->task);
    }

    public function test_runs_the_mode(): void
    {
        $map = $this->map(1, 1, 0);

        $this->call('_stopMapTask_8c02ab44')->with($this->task, $map);

        $this->shouldCopy();
        $this->shouldCopy();
        $this->shouldCopy();
        $this->shouldCall('_SndUpdateAdxVolFade_8c010a40');
        $this->shouldCall('_stopMapReached_8c02a934')->with($map)->andReturn(0);
    }

    /* layouts by byte, from the low one: courses 1, 0, 2, 3 */
    private function startsCourse(int $course, int $courseId): void
    {
        $map = $this->map(0, 2, $course);

        $this->call('_stopMapTask_8c02ab44')->with($this->task, $map);

        $this->shouldEnd($map, '_stopMapFadeOut_8c02ab1e');
        $this->shouldWriteLong($this->addressOf('_var_gameMode_8c1bb8fc'), 1);
        $this->shouldWriteLong($this->addressOf('_var_playMode_8c1bb8d0'), 0);
        $this->shouldWriteLong($this->addressOf('_var_isAttractDemo_8c1bb8d4'), 0);
        $this->shouldCall('_GameStartCourse_8c013310')->with($courseId);
    }

    public function test_kind_0_starts_course_0(): void
    {
        $this->startsCourse(0, 14);
    }

    public function test_kind_0_starts_course_3(): void
    {
        $this->startsCourse(3, 5);
    }

    public function test_kind_1_ranks_the_stops_reached(): void
    {
        $map = $this->map(1, 1, 3);
        $this->initUint32($this->addressOf('_var_tampered_8c173ca8'), 0);

        $this->call('_stopMapTask_8c02ab44')->with($this->task, $map);

        $this->shouldEnd($map, '_stopMapReached_8c02a934');
        $this->shouldCall('_CabinetRankInsert_8c02476e')->with(1, 5)->andReturn(4);
        $this->shouldCall('_showNameEntry_8c02a260')->with(1, 4, 0);
    }

    public function test_kind_1_leaks_one_in_seven(): void
    {
        $map = $this->map(1, 1, 1);
        $this->initUint32($this->addressOf('_var_tampered_8c173ca8'), 1);

        $this->call('_stopMapTask_8c02ab44')->with($this->task, $map);

        $this->shouldEnd($map, '_stopMapReached_8c02a934');
        $this->shouldCall('_rand')->andReturn(16384);
        $this->shouldCall('__modls')->with(5, 7)->using(new RiroCallingConvention())->andReturn(5);
        $this->shouldCall('_CabinetRankInsert_8c02476e')->with(0, 5)->andReturn(2);
        $this->shouldCall('_showNameEntry_8c02a260')->with(0, 2, 0);
    }

    public function test_kind_2_ranks_every_stop(): void
    {
        $map = $this->map(2, 2, 2);
        $this->initUint32($this->addressOf('_var_tampered_8c173ca8'), 1);

        $this->call('_stopMapTask_8c02ab44')->with($this->task, $map);

        $this->shouldEnd($map, '_stopMapFadeOut_8c02ab1e');
        $this->shouldCall('_rand')->andReturn(4000);
        $this->shouldCall('__modls')->with(1, 7)->using(new RiroCallingConvention())->andReturn(0);
        $this->shouldCall('_syMalloc')->with(0x1400);
        $this->shouldCall('_CabinetRankInsert_8c02476e')->with(1, 6)->andReturn(7);
        $this->shouldCall('_showNameEntry_8c02a260')->with(1, 7, 1);
    }
};
