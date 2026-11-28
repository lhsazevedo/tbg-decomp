<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_var_menuState_8c1bc7a8', 0x84);
        $this->setSize('_var_dialogQueue_8c225fbc', 0x10);
        $this->setSize('_var_menuTextboxCharLimit_8c225fb8', 4);
        $this->setSize('_var_tex_8c157af8', 4);
        $this->setSize('_init_instructorDialogs_8c044c08', 67 * 4);
    }

    public function test_requests_only_the_ending_group(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_var_dialogQueue_8c225fbc'), 2);
        $dialog = $this->alloc(8);
        $this->initUint32($dialog + 4, 0x2a);
        $this->initUint32($this->addressOf('_init_instructorDialogs_8c044c08') + 2 * 4, $dialog);

        $this->call('_EndingStart_8c01f954');

        $menuState = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->shouldCall('_selectEndingDialog_8c01f3c0');
        $this->shouldWriteLong($menuState + 0x60, 0x2a);
        $this->shouldCall('_InputInstall_8c0128cc')->with(0);
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_GameSoftResetTask_8c012f44'),
            0xffffec, // task
            0xfffff0, // state
            0
        );
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_creditsTask_8c01f658'),
            0xffffec,
            0xfffff0,
            0
        );
        $this->shouldWriteLong($menuState + 0x18, 0);
        $this->shouldCall('_njGarbageTexture')->with($this->addressOf('_var_tex_8c157af8'), 3072);
        $this->shouldCall('_MessageBoxOpenTextbox_8c02ae3e')->with(32, 384, -2.0, 576, 64, 0, 0, -1);
        $this->shouldCall('_MessageBoxSetText_8c02aefc')->with("");
        $this->shouldWriteLong($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 0);
        $this->shouldCall('_AsqInitQueues_8c011f36')->with(8, 0, 0, 8);
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldCall('_CourseMenuRequestSysResgrp_8c018568')->with(
            $menuState + 0x0c,
            $this->addressOf('_init_endingResourceGroup_8c045324')
        );
        $this->shouldCall('_RouteSetLatch_8c014330');
        $this->shouldCall('_AsqProcessQueues_8c011fe0')->with(
            $this->addressOf('_AsqNop_8c011120'),
            0,
            0,
            0,
            $this->addressOf('_RouteClearLatch_8c014322')
        );
    }
};
