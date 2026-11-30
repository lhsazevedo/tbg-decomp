<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ATTRACT_GUIDE: while the mode runs, the demo's tasks (unless
// frozen) and the frame; once it is done, the overlay's assets go and the exit
// code picks the title (0, 1) or a game (2).
return new class extends TestCase {
    private function state(int $mode, int $exit, int $frozen): int
    {
        $state = $this->alloc(0x2c);
        $this->initUint32($state + 0x00, $mode);
        $this->initUint32($state + 0x08, $frozen);
        $this->initUint32($state + 0x28, $exit);
        return $state;
    }

    private function done(int $state, string $mode): void
    {
        $this->shouldCall('_SndUpdateAdxVolFade_8c010a40');
        $this->shouldCall($mode)->with(0xbeba1337, $state)->andReturn(1);
        $this->shouldCall('_RenderQueueReset_8c02239c');
        $this->shouldWriteLongTo('_var_8c1d9094', 0);
        $this->shouldCall('_ReplayMenuFreeSessionAssets_8c016182');
        $this->shouldCall('_CourseMenuFreeResourceGroup_8c0185c4')->with($this->addressOf('_var_8c1d9094') + 4);
    }

    public function test_runs_the_demo(): void
    {
        $state = $this->state(1, 0, 0);

        $this->call('_guideTask_8c028b30')->with(0xbeba1337, $state);

        $this->shouldCall('_SndUpdateAdxVolFade_8c010a40');
        $this->shouldCall('_guideMode_8c0289ac')->with(0xbeba1337, $state)->andReturn(0);
        $this->shouldCall('_RenderQueueReset_8c02239c');
        $this->shouldCall('_TaskRunGroup_8c014b42')->with($this->addressOf('_var_tasks_8c1ba5e8'));
        $this->shouldCall('_RenderDrawFrameMainOnly_8c022910');
        $this->shouldCall('_TitleDrawCoinStatus_8c02bcdc')->with(1);
    }

    public function test_frozen_demo_only_draws(): void
    {
        $state = $this->state(0, 0, 1);

        $this->call('_guideTask_8c028b30')->with(0xbeba1337, $state);

        $this->shouldCall('_SndUpdateAdxVolFade_8c010a40');
        $this->shouldCall('_tourMode_8c0282b0')->with(0xbeba1337, $state)->andReturn(0);
        $this->shouldCall('_RenderDrawFrameMainOnly_8c022910');
        $this->shouldCall('_TitleDrawCoinStatus_8c02bcdc')->with(1);
    }

    public function test_exit_0(): void
    {
        $state = $this->state(0, 0, 0);

        $this->call('_guideTask_8c028b30')->with(0xbeba1337, $state);

        $this->done($state, '_tourMode_8c0282b0');
        $this->shouldCall('_TitleStart_8c015fd6')->with(0);
    }

    public function test_exit_1(): void
    {
        $state = $this->state(1, 1, 0);

        $this->call('_guideTask_8c028b30')->with(0xbeba1337, $state);

        $this->done($state, '_guideMode_8c0289ac');
        $this->shouldCall('_TitleStart_8c015fd6')->with(1);
    }

    public function test_exit_2_starts_a_game(): void
    {
        $state = $this->state(1, 2, 0);

        $this->call('_guideTask_8c028b30')->with(0xbeba1337, $state);

        $this->done($state, '_guideMode_8c0289ac');
        $this->shouldCall('_CabinetStartPlay_8c024976');
        $this->shouldCall('_CabinetInstallMotorSetup_8c024514');
    }
};
