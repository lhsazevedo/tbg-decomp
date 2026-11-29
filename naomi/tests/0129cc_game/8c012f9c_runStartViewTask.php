<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_RELINE_BUS: once the doors shut, a reline start takes no
 * mirror, as an Ome start does, and ends reline mode.
 */
return new class extends TestCase {
    public function test_doors_shut_in_reline_mode_drops_the_mirror_and_ends_reline_mode(): void
    {
        $task = $this->setup(relineMode: 1);

        $this->call('_runStartViewTask_8c012f9c')->with($task, 0);

        $bus = $this->addressOf('_var_busState_8c1bb9d0');
        $this->shouldWriteTo('_var_viewLayout_8c22655c', 0);
        $this->shouldWriteLong($bus + 0x268, 0); // MIRROR_NONE
        $this->shouldWriteTo('_var_relineMode_8c1d8d1c', 0);
        $this->shouldWriteLong($task + 0x08, 1);
        $this->shouldCall('_njControl3D')->with(0);
    }

    public function test_doors_shut_outside_reline_mode_takes_the_right_mirror(): void
    {
        $task = $this->setup(relineMode: 0);

        $this->call('_runStartViewTask_8c012f9c')->with($task, 0);

        $bus = $this->addressOf('_var_busState_8c1bb9d0');
        $this->shouldWriteTo('_var_viewLayout_8c22655c', 0);
        $this->shouldWriteLong($bus + 0x268, 2); // MIRROR_RIGHT
        $this->shouldWriteLong($task + 0x08, 1);
        $this->shouldCall('_njControl3D')->with(0);
    }

    private function setup(int $relineMode): int
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3c4);
        $this->setSize('_njControl3D', 4);

        $bus = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initUint32($bus + 0x27c, 0);   // speed 0.0
        $this->initUint32($bus + 0x3c0, 0);   // doors shut
        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), 0);
        $this->initUint32($this->addressOf('_var_route_8c18ad1c'), 0);
        $this->initUint32($this->addressOf('_var_currentSegment_8c228708'), 0);
        $this->initUint32($this->addressOf('_var_relineMode_8c1d8d1c'), $relineMode);

        $task = $this->alloc(0x0c);
        $this->initUint32($task + 0x08, 0);

        return $task;
    }
};
