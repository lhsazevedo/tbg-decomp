<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_NO_PAUSE: no pause menu and no soft-reset return; the task
 * runs the frame.
 */
return new class extends TestCase {
    public function test_runs_the_frame(): void
    {
        $this->setup(resetRequested: 0);

        $this->call('_pauseTask_8c012cbc');

        $this->shouldRunTheFrame();
    }

    public function test_reset_requested_with_queues_idle_still_runs_the_frame(): void
    {
        $this->setup(resetRequested: 1);

        $this->call('_pauseTask_8c012cbc');

        $this->shouldRunTheFrame();
    }

    private function shouldRunTheFrame(): void
    {
        $this->shouldCall('_RenderQueueReset_8c02239c');
        $this->shouldCall('_TaskRunGroup_8c014b42')->with($this->addressOf('_var_tasks_8c1ba5e8'));
        $this->shouldCall('_RenderDrawFrame_8c022560');
    }

    private function setup(int $resetRequested): void
    {
        $this->setSize('_RenderQueueReset_8c02239c', 4);
        $this->setSize('_TaskRunGroup_8c014b42', 4);
        $this->setSize('_RenderDrawFrame_8c022560', 4);
        $this->setSize('_var_tasks_8c1ba5e8', 4);

        $this->initUint32($this->addressOf('_var_resetRequested_8c157a78'), $resetRequested);
        $this->initUint32($this->addressOf('_var_vmBusy_8c157a7c'), 0);
        $this->initUint32($this->addressOf('_var_queuesAreInitialized_8c157a60'), 0);
    }
};
