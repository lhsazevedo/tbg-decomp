<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

// NAOMI_REPLACE_ATTRACT_DEMOS: two demos from NAOMI's table;
// NAOMI_RESIZE_DEMO_QUEUES: texture garbage collection and the queue sizes.
return new class extends TestCase {
    private function playNext(int $current, int $next, string $file, int $traffic, int $ped): void
    {
        $this->initUint32($this->addressOf('_var_demoIndex_8c1bb8d8'), $current);
        $task = $this->alloc(0x20);

        $this->call('_AttractStart_8c0159ac');

        $this->shouldCall('_TaskInstall_8c014ae8')
            ->with(
                $this->addressOf('_var_tasks_8c1ba3c8'),
                $this->addressOf('_demoLoadTask_8c01594c'),
                0xffffec,
                0xfffff0,
                0
            )->do(function ($params) use ($task) {
                $this->memory->writeUInt32($params[2], U32::of($task));
            });
        $this->shouldWriteLong($task + 0x08, 0);
        $this->shouldWriteLongTo('_var_playMode_8c1bb8d0', 2);
        $this->shouldWriteLongTo('_var_isAttractDemo_8c1bb8d4', 1);
        $this->shouldWriteLongTo('_var_demoIndex_8c1bb8d8', $current + 1);
        if ($next !== $current + 1) {
            $this->shouldWriteLongTo('_var_demoIndex_8c1bb8d8', $next);
        }
        $this->shouldCall('_njGarbageTexture')->with($this->addressOf('_var_tex_8c157af8'), 0xc00);
        $this->shouldCall('_AsqInitQueues_8c011f36')->with(3, 0, 0, 1);
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldCall('_AsqRequestDat_8c011182')->with('\\SYSTEM', $file, $this->addressOf('_var_demoBuf_8c1ba3c4'));
        $this->shouldWriteLongTo('_var_activeTrafficPreset_8c227e14', $traffic);
        $this->shouldWriteLongTo('_var_activePedPreset_8c22822c', $ped);
        $this->shouldCall('_RouteClearLatch_8c014322');
        $this->shouldCall('_AsqProcessQueues_8c011fe0')->with(
            $this->addressOf('_AsqNop_8c011120'), 0, 0, 0, $this->addressOf('_RouteSetLatch_8c014330')
        );
    }

    public function test_plays_demo1(): void
    {
        $this->playNext(0, 1, 'demo1.bin', 0x0e, 0x09);
    }

    public function test_wraps_after_two_to_demo10(): void
    {
        $this->playNext(1, 0, 'demo10.bin', 0, 0);
    }
};
