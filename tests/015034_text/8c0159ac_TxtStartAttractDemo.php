<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    public function test_basic()
    {
        $currentDemo = 2;
        $this->initUint32(
            $this->addressOf('_var_demoIndex_8c1bb8d8'), $currentDemo
        );

        $nextDemo = $currentDemo + 1;
        $nextDemoEntry =
            $this->addressOf('_init_demos_8c044154') + $nextDemo * 0xc;

        $task = $this->alloc(0x20);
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
        $this->shouldWriteLongTo('_var_demoIndex_8c1bb8d8', $nextDemo);

        $this->shouldCall('_AsqInitQueues_8c011f36')->with(1, 0, 0, 0);
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldCall('_AsqRequestDat_8c011182')->with(
            '\\SYSTEM',
            'demo0.bin',
            $this->addressOf('_var_demoBuf_8c1ba3c4')
        );

        $this->shouldWriteLongTo('_var_activeTrafficPreset_8c227e14', 0x08);
        $this->shouldWriteLongTo('_var_activePedPreset_8c22822c', 0x04);

        $this->shouldCall('_RouteClearLatch_8c014322');
        $this->shouldCall('_AsqProcessQueues_8c011fe0')
            ->with(
                $this->addressOf('_AsqNop_8c011120'),
                0,
                0,
                0,
                $this->addressOf('_RouteSetLatch_8c014330')
            );

        $this->singleCall('_TxtStartAttractDemo_8c0159ac')->with(0xbeba1337)->run();
    }

    public function test_it_loops_demos()
    {
        $currentDemo = 19;
        $this->initUint32(
            $this->addressOf('_var_demoIndex_8c1bb8d8'), $currentDemo
        );

        $nextDemo = 0;
        $nextDemoEntry =
            $this->addressOf('_init_demos_8c044154') + $nextDemo * 0xc;

        $task = $this->alloc(0x20);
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
        $this->shouldWriteLongTo('_var_demoIndex_8c1bb8d8', $currentDemo + 1);
        $this->shouldWriteLongTo('_var_demoIndex_8c1bb8d8', $nextDemo);

        $this->shouldCall('_AsqInitQueues_8c011f36')->with(1, 0, 0, 0);
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldCall('_AsqRequestDat_8c011182')->with(
            '\\SYSTEM',
            'demo2.bin',
            $this->addressOf('_var_demoBuf_8c1ba3c4')
        );

        $this->shouldWriteLongTo('_var_activeTrafficPreset_8c227e14', 0x1e);
        $this->shouldWriteLongTo('_var_activePedPreset_8c22822c', 0x15);

        $this->shouldCall('_RouteClearLatch_8c014322');
        $this->shouldCall('_AsqProcessQueues_8c011fe0')
            ->with(
                $this->addressOf('_AsqNop_8c011120'),
                0,
                0,
                0,
                $this->addressOf('_RouteSetLatch_8c014330')
            );

        $this->singleCall('_TxtStartAttractDemo_8c0159ac')->with(0xbeba1337)->run();
    }

    public function test_it_wraps_after_ten_demos()
    {
        // The index wraps at 10: only the first two listings of the table play.
        $currentDemo = 9;
        $this->initUint32(
            $this->addressOf('_var_demoIndex_8c1bb8d8'), $currentDemo
        );

        $nextDemo = 0;
        $nextDemoEntry =
            $this->addressOf('_init_demos_8c044154') + $nextDemo * 0xc;

        $task = $this->alloc(0x20);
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
        $this->shouldWriteLongTo('_var_demoIndex_8c1bb8d8', $currentDemo + 1);
        $this->shouldWriteLongTo('_var_demoIndex_8c1bb8d8', $nextDemo);

        $this->shouldCall('_AsqInitQueues_8c011f36')->with(1, 0, 0, 0);
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldCall('_AsqRequestDat_8c011182')->with(
            '\\SYSTEM',
            'demo2.bin',
            $this->addressOf('_var_demoBuf_8c1ba3c4')
        );

        $this->shouldWriteLongTo('_var_activeTrafficPreset_8c227e14', 0x1e);
        $this->shouldWriteLongTo('_var_activePedPreset_8c22822c', 0x15);

        $this->shouldCall('_RouteClearLatch_8c014322');
        $this->shouldCall('_AsqProcessQueues_8c011fe0')
            ->with(
                $this->addressOf('_AsqNop_8c011120'),
                0,
                0,
                0,
                $this->addressOf('_RouteSetLatch_8c014330')
            );

        $this->singleCall('_TxtStartAttractDemo_8c0159ac')->with(0xbeba1337)->run();
    }

    protected function resolveSymbols(): void
    {
        // Functions
        $this->setSize('_RouteGetLatch_8c01432a', 4);
    }

    protected function isAsmObject(): bool
    {
        return str_contains($this->objectFile, '/asm/');
    }
};
