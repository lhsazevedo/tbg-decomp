<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_SOUND_LOADS_OWN_FILES: once GameInit's assets are in, the task
 * hands over at once (sound loads its own files), after title's ROM texture
 * (NAOMI_CHANGE_TITLE_ROM_TEXTURE). State 1 is DC's, now unreachable.
 */
return new class extends TestCase {
    public function test_state0_waits_for_the_latch(): void
    {
        $task = $this->setup(state: 0);

        $this->call('_bootTask_8c013388')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
    }

    public function test_state0_latch_set_hands_over_to_the_title(): void
    {
        $task = $this->setup(state: 0);

        $njm = $this->alloc(0x08);
        $this->initUint32($njm + 4, 42);
        $this->initUint32($this->addressOf('_var_fuuNjm_8c1bc448'), $njm);

        $this->call('_bootTask_8c013388')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
        $this->shouldWrite($task + 8, 1);
        $this->shouldWriteFloat($this->addressOf('_var_fuuLastFrame_8c1bc450'), 41.0);
        $this->shouldCall('_TitleLoadPromptTexture_8c02b8a4');
        $this->shouldCall('_TaskUninstall_8c014b66')->with($task);
        $this->shouldCall('_SndInit_8c010e18')->with("\\SOUND");
        $this->shouldWriteTo('_var_lcdAnimActive_8c2260a8', 1);
        $this->shouldCall('_TitleStart_8c015fd6')->with(0);
    }

    public function test_state1_waits_for_the_latch(): void
    {
        $task = $this->setup(state: 1);

        $this->call('_bootTask_8c013388')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
    }

    public function test_state1_latch_set_hands_over_to_the_title(): void
    {
        $task = $this->setup(state: 1);

        $this->call('_bootTask_8c013388')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
        $this->shouldCall('_AsqFreeQueues_8c011f7e');
        $this->shouldCall('_TaskUninstall_8c014b66')->with($task);
        $this->shouldCall('_SndInit_8c010e18')->with("\\SOUND");
        $this->shouldWriteTo('_var_lcdAnimActive_8c2260a8', 1);
        $this->shouldCall('_TitleStart_8c015fd6')->with(0);
    }

    private function setup(int $state): int
    {
        $task = $this->alloc(0x0c);
        $this->initUint32($task + 8, $state);

        return $task;
    }
};
