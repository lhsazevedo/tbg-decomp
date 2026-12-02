<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * GameInit starts NAOMI's I/O first and brings it up after the boot requests
 * (NAOMI_CHANGE_ARCADE_IO); more texture memory and vertex buffers
 * (NAOMI_CHANGE_GRAPHICS_MEMORY); 023be8's vibration reset
 * (NAOMI_CHANGE_CABINET_VIB_PLAYER); njPrint (NAOMI_CHANGE_INIT_PRINT); NAOMI's
 * queue sizes, \COMMON door motion and warning sheet
 * (NAOMI_CHANGE_BOOT_ASSETS); the arcade loading screen instead of DC's
 * (NAOMI_CHANGE_ARCADE_LOADING_SCREEN); the common menu resources
 * (NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT); the guide's bus camera word
 * (NAOMI_CHANGE_ATTRACT_GUIDE); title's course variants
 * (NAOMI_CHANGE_COURSE_VARIANTS); a random seed from the system
 * (NAOMI_CHANGE_BOOT_RANDOM_SEED); and the checksum-fail state
 * (NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS). No stores to var_8c226434/438
 * (Rev A).
 */
return new class extends TestCase {
    public function test_vga_with_a_saved_sound_mode(): void
    {
        $this->setup();

        $this->call('_GameInit_8c0134ec');

        $this->shouldCall('_CabinetInit_8c024e8e');
        $this->shouldCall('_njSetTextureMemorySize')->with(0x2c0000);
        $this->shouldCall('_syCblCheckCable')->andReturn(0); // SYE_CBL_CABLE_VGA
        $this->shouldCall('_SbInitSystem_8c0149b0')->with(0x31, 0, 2); // NJD_RESOLUTION_VGA, RGB565
        $this->shouldInitGraphics();
        $this->shouldCall('_SndGetSoundMode_8c010924')->andReturn(1);
        $this->shouldWriteByteTo('_var_soundMode_8c226070', 1);
        $this->shouldCall('_SndSetSoundMode_8c0108c0')->with(1);
        $this->shouldInitTheRest();
    }

    public function test_ntsc_without_a_saved_sound_mode(): void
    {
        $this->setup();

        $this->call('_GameInit_8c0134ec');

        $this->shouldCall('_CabinetInit_8c024e8e');
        $this->shouldCall('_njSetTextureMemorySize')->with(0x2c0000);
        $this->shouldCall('_syCblCheckCable')->andReturn(3);
        $this->shouldCall('_SbInitSystem_8c0149b0')->with(0x38, 0, 2); // NJD_RESOLUTION_640x480_NTSCNI, RGB565
        $this->shouldCall('_njSetAspect')->with(1.0, 0.91);
        $this->shouldInitGraphics();
        $this->shouldCall('_SndGetSoundMode_8c010924')->andReturn(-1);
        $this->shouldWriteByteTo('_var_soundMode_8c226070', 0xff);
        $this->shouldCall('_SndSetSoundMode_8c0108c0')->with(0); // SYD_CFG_STEREO
        $this->shouldInitTheRest();
    }

    private int $installedTask;

    private function setup(): void
    {
        $this->setSize('_var_menuState_8c1bc7a8', 0x6c);
        $this->setSize('_var_currentCourse_8c1bb868', 0x50);
        $this->setSize('_var_8c1d8d8c', 0x0c);
        $this->setSize('_var_checksumFailed_8c173cac', 4);
        $this->setSize('_var_8c173cb4', 4);

        $this->installedTask = $this->alloc(0x0c);
        $this->initUint32(0xffffb4, $this->installedTask);
    }

    private function shouldInitGraphics(): void
    {
        $this->shouldCall('_njInitMatrix')->with($this->addressOf('_var_matrix_8c2f8ca0'), 16, 0);
        $this->shouldCall('_njInit3D')->with($this->addressOf('_var_vbuf_8c255ca0'), 2048);
        $this->shouldCall('_njInitVertexBuffer')->with(960000, 320000, 320000, 480000, 30000);
        $this->shouldCall('_njInitTextureBuffer')->with($this->addressOf('_var_texbuf_8c277ca0'), 0x80800);
        $this->shouldCall('_njInitTexture')->with($this->addressOf('_var_tex_8c157af8'), 3072);
        $this->shouldCall('_njInitCacheTextureBuffer')->with($this->addressOf('_var_cachebuf_8c235ca0'), 0x20000);
        $this->shouldCall('_njInitShape')->with($this->addressOf('_var_shapebuf_8c2f84a0'));
        $this->shouldCall('_syRtcInit');
    }

    private function shouldInitTheRest(): void
    {
        $info = 0xffffbc;

        $this->shouldCall('_CabinetVibReset_8c0243a2');
        $this->shouldCall('_BupInit_8c014b8c');
        $this->shouldCall('_njInitPrint')->with(0, 0x80, 0);
        $this->shouldCall('_njPrintSize')->with(16);

        $this->shouldCall('_njSetTextureInfo')->with(
            $info,
            $this->addressOf('_var_texbuf_8c277ca0'),
            0xb01, // NJD_TEXFMT_STRIDE | NJD_TEXFMT_RGB_565
            256,
            512,
        );
        $this->shouldCall('_njSetTextureName')->with(
            $this->addressOf('_var_renderTexname_8c18acf8'),
            $info,
            999,
            0x40800000, // NJD_TEXATTR_TYPE_MEMORY | NJD_TEXATTR_GLOBALINDEX
        );
        $this->shouldCall('_njSetRenderWidth')->with(256);
        $this->shouldCall('_njLoadTexture')->with($this->addressOf('_init_renderTexlist_8c03bf44'));

        $this->shouldCall('_TaskInitGroup_8c014a9c')->with($this->addressOf('_var_tasks_8c1ba3c8'), 0x10);
        $this->shouldCall('_TaskInitGroup_8c014a9c')->with($this->addressOf('_var_tasks_8c1ba5e8'), 0x10);
        $this->shouldCall('_TaskInitGroup_8c014a9c')->with($this->addressOf('_var_tasks_8c1ba808'), 0x20);
        $this->shouldCall('_TaskInitGroup_8c014a9c')->with($this->addressOf('_var_tasks_8c1bac28'), 0x40);
        $this->shouldCall('_TaskInitGroup_8c014a9c')->with($this->addressOf('_var_tasks_8c1bb448'), 0x20);

        $this->shouldWriteLong($this->addressOf('_var_currentCourse_8c1bb868') + 0x04, -1);

        $this->shouldCall('_RouteClearModelSlots_8c013bbc')->with($this->addressOf('_var_routeModelSlots_8c1bbddc'), 0x20);
        $this->shouldCall('_RouteClearModelSlots_8c013bbc')->with($this->addressOf('_var_pedestrianAssets_8c1bbfdc'), 0x41);

        $this->shouldWriteTo('_var_routeModels_8c1bc3ec', -1);
        $this->shouldWriteTo('_var_segmentModels_8c1bc3f0', -1);
        $this->shouldWriteTo('_var_trafficModels_8c1bc3f4', -1);

        $this->shouldCall('_TileStreamClearSlots_8c02171c');
        $this->shouldCall('_SceneObjectsClearAssetRequestTable_8c029acc');
        $this->shouldCall('_MessageBoxClearAssets_8c02aa28');

        $this->shouldWriteTo('_var_messageTextBoxes_8c1bc404', -1);
        $this->shouldWriteTo('_var_pedGroupCount_8c228234', -1);
        $this->shouldWriteTo('_var_trafficSignalTasks_8c227e20', -1);
        $this->shouldWriteTo('_var_trafficSignalFrames_8c227e24', -1);
        $this->shouldWriteTo('_var_stopTaskGroup_8c2288f8', -1);
        $this->shouldWriteTo('_var_interiorTexlist_8c1bc438', -1);
        $this->shouldWrite($this->addressOf('_var_menuState_8c1bc7a8') + 0x0, -1);
        $this->shouldWrite($this->addressOf('_var_menuState_8c1bc7a8') + 0xc, -1);
        $this->shouldWriteTo('_var_resourceGroup_8c2263a8', -1);
        $this->shouldWriteTo('_var_saveBuf_8c1ba2e0', -1);
        $this->shouldWriteTo('_var_backupFileImageBuf_8c1ba348', -1);
        $this->shouldWriteTo('_var_vmuIconFileBuf_8c1ba344', -1);
        $this->shouldWriteTo('_var_currentSysResGroupInfo_8c225fb0', -1);
        $this->shouldWriteTo('_var_demoBuf_8c1ba3c4', -1);
        $this->shouldWriteTo('_var_vmGameBuf_8c1bc454', -1);
        $this->shouldWriteTo('_var_selectedVm_8c1ba34c', -1);

        $this->shouldWriteTo('_var_titleActive_8c1bb8c4', 0);
        $this->shouldWriteTo('_var_demoIndex_8c1bb8d8', 100);
        $this->shouldWriteTo('_var_loadScreenActive_8c157a6c', 0);

        $this->shouldCall('_VmGameResetLcdAnims_8c01c8dc');
        $this->shouldCall('_FileSelectResetOptionDefaults_8c0189d2');
        $this->shouldCall('_njSetBorderColor')->with(0);
        $this->shouldCall('_VmGameSetLcdAnim_8c01c8fc')->with(3);
        $this->shouldCall('_VmGameUpdateLcd_8c01c910');

        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_bootTask_8c013388'),
            0xffffb4,
            0xffffb8,
            0
        );
        $this->shouldWrite($this->installedTask + 0x08, 0);

        $this->shouldCall('_AsqInitQueues_8c011f36')->with(19, 8, 1, 9);
        $this->shouldCall('_AsqResetQueues_8c011f6c');

        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "mark_parts.dat", $this->addressOf('_var_markPartsDat_8c1bc41c'));
        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "mark.dat", $this->addressOf('_var_markDat_8c1bc420'));
        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "busstop_parts.dat", $this->addressOf('_var_busstopPartsDat_8c1bc428'));
        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "busstop.dat", $this->addressOf('_var_busstopDat_8c1bc42c'));

        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "bus_font.fff", $this->addressOf('_var_busFont_8c1ba1c8'));
        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "vm_bus.lcd", $this->addressOf('_var_lcdAnimBus_8c2260ac'));
        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "vm_danger.lcd", $this->addressOf('_var_lcdAnimDanger_8c2260b8'));
        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "now_loading.lcd", $this->addressOf('_var_lcdAnimLoading_8c2260c4'));

        $this->shouldCall('_AsqRequestPvm_8c011ac0')->with("\\SYSTEM", "fuu.pvm", $this->addressOf('_var_fuuTexlist_8c1bc440'), 1, 0);
        $this->shouldCall('_AsqRequestNj_8c011492')->with("\\SYSTEM", "fuu.njd", $this->addressOf('_var_fuuNj_8c1bc444'), 0);
        $this->shouldCall('_AsqRequestNj_8c011492')->with("\\SYSTEM", "fuu.njm", $this->addressOf('_var_fuuNjm_8c1bc448'), 0);
        $this->shouldCall('_AsqRequestNj_8c011492')->with("\\COMMON", "3s_bus_m2.njm", $this->addressOf('_var_busDoorMotion_8c1bc410'), 0);
        $this->shouldCall('_AsqRequestNj_8c011492')->with("\\COMMON", "3s_bus_m2.njs", $this->addressOf('_var_busDoorShape_8c1bc414'), 0);

        $warning = $this->addressOf('_var_8c1d8d8c');
        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "warning_parts.dat", $warning + 0x04);
        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "warning.dat", $warning + 0x08);
        $this->shouldCall('_AsqRequestPvm_8c011ac0')->with("\\SYSTEM", "warning.pvm", $warning, 1, 0);
        $this->shouldCall('_RouteRequestLoadingScreen_8c026b54');
        $this->shouldCall('_CourseMenuRequestCommonResources_8c01852c');

        $this->shouldCall('_RouteClearLatch_8c014322');
        $this->shouldCall('_AsqProcessQueues_8c011fe0')->with($this->addressOf('_AsqNop_8c011120'), 0, 0, 0, $this->addressOf('_RouteSetLatch_8c014330'));
        $this->shouldWriteTo('_var_gdErr_8c18ad14', 0);
        $this->shouldCall('_gdFsEntryErrFuncAll')->with($this->addressOf('_usrGdErrFunc_8c0134d6'), 0);

        $this->shouldCall('_CabinetStart_8c024e4c');
        $this->shouldCall('_AttractClearBusCamera_8c0281ba');
        $this->shouldCall('_TitleResetCourseVariants_8c02a2ce');
        $this->shouldCall('_nlaGetTotalTime')->andReturn(0xcafe0001);
        $this->shouldCall('_srand')->with(0xcafe0001); // njRandomSeed
        $this->shouldWriteTo('_var_checksumFailed_8c173cac', 0);
        $this->shouldWriteTo('_var_8c173cb4', 0);
    }
};
