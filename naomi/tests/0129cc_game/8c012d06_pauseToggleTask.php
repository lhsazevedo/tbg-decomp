<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_NO_PAUSE: Start no longer toggles the freeze and a soft reset
 * no longer returns to the title; var_pauseActive_8c1bb8cc still gates the
 * tasks.
 */
return new class extends TestCase {
    public function test_reset_requested_and_start_pressed_while_unpaused_runs_tasks(): void
    {
        $this->setup(resetRequested: 1, pauseActive: 0);

        $this->call('_pauseToggleTask_8c012d06');

        $this->shouldCall('_RenderQueueReset_8c02239c');
        $this->shouldCall('_TaskRunGroup_8c014b42')->with($this->addressOf('_var_tasks_8c1ba5e8'));
        $this->shouldCall('_RenderDrawFrameMainOnly_8c022910');
    }

    public function test_start_pressed_while_paused_skips_tasks(): void
    {
        $this->setup(resetRequested: 0, pauseActive: 1);

        $this->call('_pauseToggleTask_8c012d06');

        $this->shouldCall('_RenderDrawFrameMainOnly_8c022910');
    }

    private function setup(int $resetRequested, int $pauseActive): void
    {
        $this->setSize('_RenderQueueReset_8c02239c', 4);
        $this->setSize('_TaskRunGroup_8c014b42', 4);
        $this->setSize('_RenderDrawFrameMainOnly_8c022910', 4);
        $this->setSize('_var_tasks_8c1ba5e8', 4);

        $periph = $this->alloc(0x34);
        $this->initUint32($periph + 0x10, 8); // PDD_DGT_ST pressed
        $this->initUint32($this->addressOf('_var_peripheral_8c1ba358'), $periph);

        $this->initUint32($this->addressOf('_var_resetRequested_8c157a78'), $resetRequested);
        $this->initUint32($this->addressOf('_var_vmBusy_8c157a7c'), 0);
        $this->initUint32($this->addressOf('_var_queuesAreInitialized_8c157a60'), 0);
        $this->initUint32($this->addressOf('_var_pauseActive_8c1bb8cc'), $pauseActive);
    }
};
