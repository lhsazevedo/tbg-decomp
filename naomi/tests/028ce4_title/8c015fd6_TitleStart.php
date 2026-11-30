<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $task = 0x00c0ffc0;
    private int $block = 0x00c0ff00;

    private function start(int $sum): void
    {
        foreach (['_var_relineMode_8c1d8d1c', '_InputInstall_8c0128cc', '_njSetBackColor', '_var_tasks_8c1ba3c8',
            '_TaskInstall_8c014ae8', '_var_titleActive_8c1bb8c4', '_var_tex_8c157af8', '_njGarbageTexture',
            '_MessageBoxOpenTextbox_8c02ae3e', '_CabinetApplyVolume_8c024294', '_AsqInitQueues_8c011f36',
            '_AsqResetQueues_8c011f6c', '_var_currentSysResGroupInfo_8c225fb0',
            '_CourseMenuRequestSysResgrp_8c018568', '_RouteSetLatch_8c014330', '_RouteClearLatch_8c014322',
            '_AsqNop_8c011120', '_AsqProcessQueues_8c011fe0', '_FUN_8c048f4c', '_srand', '_var_tampered_8c173ca8',
            '_syMalloc', '_init_8c058a44', '_CartWriteRam_8c0474c4', '_CartReadDecrypted_8c047508',
            '_syFree'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $this->initUint32(0xffffdc, $this->task);
        for ($i = 0; $i < 48; $i++) {
            $this->initUint8($this->block + $i, $i * 5);
        }
        $this->initUint32($this->block + 48, $sum);

        $this->call('_TitleStart_8c015fd6')->with(3);

        $menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->shouldWriteLong($this->addressOf('_var_relineMode_8c1d8d1c'), 0);
        $this->shouldCall('_InputInstall_8c0128cc')->with(0);
        $this->shouldCall('_njSetBackColor')->with(0, 0, 0);
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_titleTask_8c02c690'),
            0xffffdc,
            0xffffe0,
            0,
        );
        $this->shouldWriteLong($menu + 0x18, 0);
        $this->shouldWriteLong($menu + 0x64, 0);
        $this->shouldWriteLong($this->task + 0x08, 3);
        $this->shouldWriteLong($this->addressOf('_var_titleActive_8c1bb8c4'), 1);
        $this->shouldWriteLong($this->addressOf('_var_gameStarted_8c1d9128'), 0);
        $this->shouldWriteLong($this->addressOf('_var_loadingStarted_8c1d90a4'), 0);
        $this->shouldCall('_njGarbageTexture')->with($this->addressOf('_var_tex_8c157af8'), 0xc00);
        $this->shouldCall('_MessageBoxOpenTextbox_8c02ae3e')->with(0x20, 0x178, -2.0, 0x240, 0x40, 0, 0, -1);
        $this->shouldCall('_CabinetApplyVolume_8c024294')->with(0);
        $this->shouldWriteLong($menu + 0x78, 0);
        $this->shouldCall('_AsqInitQueues_8c011f36')->with(8, 0, 0, 8);
        $this->shouldCall('_AsqResetQueues_8c011f6c');
        $this->shouldWriteLong($this->addressOf('_var_currentSysResGroupInfo_8c225fb0'), 0xffffffff);
        $this->shouldCall('_CourseMenuRequestSysResgrp_8c018568')->with(
            $menu + 0x0c,
            $this->addressOf('_init_titleResourceGroup_8c044254'),
        );
        $this->shouldCall('_RouteSetLatch_8c014330');
        $this->shouldCall('_AsqProcessQueues_8c011fe0')->with(
            $this->addressOf('_AsqNop_8c011120'),
            0,
            0,
            0,
            $this->addressOf('_RouteClearLatch_8c014322'),
        );
        $this->shouldCall('_FUN_8c048f4c')->andReturn(1234);
        $this->shouldCall('_srand')->with(1234);
        $this->shouldWriteLong($this->addressOf('_var_tampered_8c173ca8'), 1);
        $this->shouldCall('_syMalloc')->with(52)->andReturn($this->block);
        $this->shouldCall('_CartWriteRam_8c0474c4')->with(0x2000000, $this->addressOf('_init_8c058a44'), 56);
        $this->shouldCall('_CartReadDecrypted_8c047508')->with(0x2000000, $this->block, 52, 0x1593);
    }

    public function test_a_good_sum_clears_the_flag(): void
    {
        // 5 * (0 + 1 + ... + 47)
        $this->start(5640);

        $this->shouldWriteLong($this->addressOf('_var_tampered_8c173ca8'), 0);
        $this->shouldCall('_syFree')->with($this->block);
    }

    public function test_a_bad_sum_keeps_it(): void
    {
        $this->start(5641);

        $this->shouldWriteLong($this->addressOf('_var_tampered_8c173ca8'), 1);
        $this->shouldCall('_syFree')->with($this->block);
    }
};
