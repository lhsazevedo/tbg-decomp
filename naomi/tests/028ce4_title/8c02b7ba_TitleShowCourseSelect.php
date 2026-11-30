<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_installs_the_task_and_loads_the_textures(): void
    {
        foreach (['_var_tasks_8c1ba3c8', '_TaskInstall_8c014ae8', '_memset', '_njGarbageTexture',
            '_var_tex_8c157af8', '_CabinetClearMacFiles_8c0240c8', '_CabinetQueueMacFile_8c0240a0',
            '_CabinetLoadMacFiles_8c024012', '_CabinetLoadTexture_8c023fd4', '_AsqInitQueues_8c011f36',
            '_AsqResetQueues_8c011f6c', '_RouteSetLatch_8c014330', '_RouteClearLatch_8c014322',
            '_AsqNop_8c011120', '_AsqProcessQueues_8c011fe0'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $select = $this->alloc(0x7c);
        $this->initUint32($select + 0x78, 0x0c0ffee0);
        $this->initUint32(0xffffec, $select);

        $this->call('_TitleShowCourseSelect_8c02b7ba');

        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_courseSelectTask_8c02b6a4'),
            0xfffff0,
            0xffffec,
            0x7c,
        );
        $this->shouldCall('_memset')->with($select, 0, 0x7c);
        $this->shouldCall('_initCourseSelect_8c02b720')->with($select);
        $this->shouldCall('_njGarbageTexture')->with($this->addressOf('_var_tex_8c157af8'), 0xc00);
        $this->shouldWriteLong($select + 0x70, $select + 0x64);
        $this->shouldWriteLong($select + 0x74, 1);
        $this->shouldCall('_CabinetClearMacFiles_8c0240c8');
        $this->shouldCall('_CabinetQueueMacFile_8c0240a0')->with(12, $select + 0x78);
        $this->shouldCall('_CabinetLoadMacFiles_8c024012');
        $this->shouldCall('_CabinetLoadTexture_8c023fd4')->with(0x0c0ffee0, $select + 0x38, 0x30d4a);
        $this->shouldCall('_AsqInitQueues_8c011f36')->with(1, 0, 1, 0);
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldCall('_requestCourseSheet_8c02ae10')->with($select);
        $this->shouldCall('_RouteSetLatch_8c014330');
        $this->shouldCall('_AsqProcessQueues_8c011fe0')->with(
            $this->addressOf('_AsqNop_8c011120'),
            0,
            0,
            0,
            $this->addressOf('_RouteClearLatch_8c014322'),
        );
    }
};
