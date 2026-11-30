<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_installs_the_task_and_loads_its_textures(): void
    {
        foreach (['_var_tasks_8c1ba3c8', '_TaskInstall_8c014ae8', '_njGarbageTexture', '_var_tex_8c157af8',
            '_AsqInitQueues_8c011f36', '_AsqResetQueues_8c011f6c', '_RouteRequestQuadSheet_8c026a7a',
            '_RouteSetLatch_8c014330', '_RouteClearLatch_8c014322', '_AsqNop_8c011120',
            '_AsqProcessQueues_8c011fe0'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $state = $this->alloc(0xc4);
        $this->initUint32(0xffffe4, $state);

        $this->call('_showNameEntry_8c02a260')->with(1, 6, 2);

        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_nameEntryTask_8c02a0cc'),
            0xffffe8,
            0xffffe4,
            0xc4,
        );
        $this->shouldCall('_initNameEntry_8c02a138')->with($state, 1, 6, 2);
        $this->shouldCall('_njGarbageTexture')->with($this->addressOf('_var_tex_8c157af8'), 0xc00);
        $this->shouldCall('_AsqInitQueues_8c011f36')->with(1, 0, 2, 0);
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldCall('_RouteRequestQuadSheet_8c026a7a')->with(
            $this->addressOf('_var_rankingSheet_8c1d912c'),
            $this->addressOf('_init_nameEntryTextures_8c0620a0'),
            'name_entry.bin',
            2,
        );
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
