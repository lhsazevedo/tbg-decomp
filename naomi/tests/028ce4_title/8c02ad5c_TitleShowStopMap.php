<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_installs_the_task_and_loads_the_map(): void
    {
        foreach (['_var_tasks_8c1ba3c8', '_TaskInstall_8c014ae8', '_njSetBackColor', '_njGarbageTexture',
            '_var_tex_8c157af8', '_AsqInitQueues_8c011f36', '_AsqResetQueues_8c011f6c',
            '_RouteSetLatch_8c014330', '_RouteClearLatch_8c014322', '_AsqNop_8c011120',
            '_AsqProcessQueues_8c011fe0'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $state = $this->alloc(0x24);
        $this->initUint32(0xffffe4, $state);

        $this->call('_TitleShowStopMap_8c02ad5c')->with(1);

        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_stopMapTask_8c02ab44'),
            0xffffe8,
            0xffffe4,
            0x24,
        );
        $this->shouldCall('_initStopMap_8c02ad18')->with($state, 1);
        $this->shouldCall('_njSetBackColor')->with(0xff000000, 0xff000000, 0xff000000);
        $this->shouldCall('_njGarbageTexture')->with($this->addressOf('_var_tex_8c157af8'), 0xc00);
        $this->shouldCall('_AsqInitQueues_8c011f36')->with(2, 0, 0, 1);
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldCall('_requestMap_8c02a4a8')->with($state);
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
