<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_uninstalls_itself_once_done(): void
    {
        $this->setSize('_TaskUninstall_8c014b66', 4);
        $task = $this->alloc(0x20);
        $state = $this->alloc(0x0c);

        $this->call('_motorSetupTask_8c0244f4')->with($task, $state);

        $this->shouldCall('_motorSetupStep_8c0243e0')->with($state)->andReturn(1);
        $this->shouldCall('_TaskUninstall_8c014b66')->with($task);
    }

    public function test_keeps_going(): void
    {
        $this->setSize('_TaskUninstall_8c014b66', 4);
        $state = $this->alloc(0x0c);

        $this->call('_motorSetupTask_8c0244f4')->with($this->alloc(0x20), $state);

        $this->shouldCall('_motorSetupStep_8c0243e0')->with($state)->andReturn(0);
    }
};
