<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: the back color is set when the task starts.
// REV_A_FIX_ROUTE_LOAD_STALE_POINTERS: NAOMI clears the two pointers.
return new class extends TestCase {
    /** Install routeLoadTask_8c014338 and prime the asset queues for the load screen. */
    public function test_installs_task_and_inits_queues(): void
    {
        $this->setSize('_var_tasks_8c1ba3c8', 4);
        $this->setSize('_var_loadScreenActive_8c157a6c', 4);
        $this->setSize('_var_tex_8c157af8', 4);
        $this->setSize('_njGarbageTexture', 4);

        $installedTask = $this->alloc(0x20);
        $installedState = $this->alloc(0x1c);

        $this->call('_RouteInstallLoad_8c0144fc');

        $this->shouldWriteLong($this->addressOf('_var_routeModelIndexes_8c18adb0'), 0);
        $this->shouldWriteLong($this->addressOf('_var_viewParams_8c18ad28'), 0);
        $this->shouldWriteLong($this->addressOf('_var_loadScreenActive_8c157a6c'), 1);
        $this->shouldCall('_TaskInstall_8c014ae8')
            ->with(
                $this->addressOf('_var_tasks_8c1ba3c8'),
                $this->addressOf('_routeLoadTask_8c014338'),
                0xffffec,
                0xfffff0,
                0,
            )
            ->do(function ($params) use ($installedTask, $installedState) {
                $this->memory->writeUInt32($params[2], U32::of($installedTask));
                $this->memory->writeUInt32($params[3], U32::of($installedState));
            });
        $this->shouldWriteLong($installedTask + 0x08, 0);
        $this->shouldWriteLong($installedTask + 0x0c, 0);
        $this->shouldCall('_njGarbageTexture')->with($this->addressOf('_var_tex_8c157af8'), 0xc00);
        $this->shouldCall('_AsqInitQueues_8c011f36')->with(0x20, 0x800, 0x800, 0x40);
    }
};
