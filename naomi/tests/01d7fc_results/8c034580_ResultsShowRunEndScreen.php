<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_RUN_END_SCREEN.
return new class extends TestCase {
    public function test_clears_the_state_and_installs_the_task(): void
    {

        $this->call('_ResultsShowRunEndScreen_8c034580');

        $this->shouldCall('_memset')->with($this->addressOf('_var_runEndScreen_8c242d6c'), 0, 8);
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_runEndScreenTask_8c034524'),
            0xfffff0,
            0xfffff4,
            0,
        );
        $this->shouldWriteLong($this->addressOf('_var_runEndScreen_8c242d6c'), 0);
    }
};
