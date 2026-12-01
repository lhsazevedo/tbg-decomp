<?php

// NAOMI_CHANGE_DATA_EMPTY_IN_CABINET: "DATA EMPTY" is game's.

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;
use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;

return new class extends TestCase {
    public function test_case0_readsFirstItem()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $queueSize = 16;
        $pvmQueue = $this->alloc($queueSize * $sizeOfQueuedPvm);

        $dataEmptyStrAddress = $this->allocString('DATA EMPTY');
        $dirStrAddress = $this->allocString('\\DIR');

        $this->initUint32($this->addressOf('_var_queueBaseDir_8c157a80'), $dataEmptyStrAddress);

        // Pvm queue has 3 items
        $currentQueuedPvm = $pvmQueue;
        $pvm1Dest = $this->alloc(4);
        $this->initUint32($currentQueuedPvm + 0x00, $dirStrAddress); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe0002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, $pvm1Dest); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 2); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe0005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 0); // int loaded_0x14;

        $currentQueuedPvm += $sizeOfQueuedPvm;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe1001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe1002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, 0xcafe1003); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 0xcafe1004); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe1005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 0); // int loaded_0x14;

        $currentQueuedPvm += $sizeOfQueuedPvm;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe2001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe2002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, 0xcafe2003); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 0xcafe2004); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe2005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 0); // int loaded_0x14;

        $this->initUint32(
            $this->addressOf('_var_pvmQueueRear_8c157ac0'),
            $pvmQueue + 3 * $sizeOfQueuedPvm
        );

        $taskPtr = $this->alloc(0x20);
        // task->phase_0x08
        $this->initUint32($taskPtr + 0x08, 0);
        // task->queuedPvm_0x18 points to the first item in the queue
        $this->initUint32($taskPtr + 0x18, $pvmQueue);

        $sizeLocal = 0xffffd4;

        /// First iteration

        $this->shouldCall('_strcmp')
            ->with($dataEmptyStrAddress, $dirStrAddress)
            ->andReturn(1);

        $this->shouldWriteTo('_var_queueBaseDir_8c157a80', $dirStrAddress);
        $this->shouldCall('_gdFsChangeDir')->with($dirStrAddress);

        $this->shouldCall('_gdFsOpen')
            ->with(0xcafe0002, 0)
            ->andReturn(0xf5f50000);

        // task->gdfs_0x0c = gdFsOpen(...)
        $this->shouldWrite($taskPtr + 0x0c, 0xf5f50000);

        $this->shouldCall('_gdFsGetFileSctSize')
            ->with(0xf5f50000, $sizeLocal)
            ->do(function (...$params) use ($sizeLocal) {
                $this->writeUInt32($sizeLocal, 0, U32::of(0x100));
            })
            ->andReturn(1);

        // $this->shouldCall('_syMalloc')
        //     ->with(0x100 * 2048)
        //     ->andReturn(0xbebacafe);
        // $this->shouldWrite($pvm1Dest, 0xbebacafe);

        $this->shouldWriteTo('_var_queueBuffer_8c157a84', $this->addressOf('_var_texbuf_8c277ca0'));

        $this->shouldCall('_gdFsRead')
            ->with(0xf5f50000, 0x100, $this->addressOf('_var_texbuf_8c277ca0'))
            ->andReturn(0); // GDD_ERR_OK

        $this->shouldCall('_gdFsClose')
            ->with(0xf5f50000);

        $this->shouldWrite($pvmQueue + 0 * $sizeOfQueuedPvm + 0x14, 1);

        $this->shouldCall('_syMalloc')->with(8)->andReturn(0xa110c001);
        $this->shouldWrite($pvm1Dest, 0xa110c001);

        $texname = $this->alloc(2 * 0x0c);
        $this->shouldCall('_syMalloc')->with(2 * 0x0c)->andReturn($texname);

        $this->shouldWrite($texname + 0x00 + 0x04, 0xcafe0005);
        $this->shouldWrite($texname + 0x0c + 0x04, 0xcafe0005);

        $this->shouldCall('_syMalloc')->with(2 * 0x1c)->andReturn(0xa110c002);

        $this->shouldCall('_njSetPvmTextureList')
            ->with(0xa110c001, $texname, 0xa110c002, 2);

        $this->shouldCall('_njLoadTexturePvmMemory')
            ->with($this->addressOf('_var_texbuf_8c277ca0'), 0xa110c001);   

        $this->shouldWrite($taskPtr + 0x18, $pvmQueue + $sizeOfQueuedPvm);
        $this->shouldWrite($taskPtr + 0x08, 0);
        // $this->shouldWrite($pvmQueue + 0x0c, 1);

        $this->singleCall('_taskLoadQueuedPvms_8c011b00')
            ->with($taskPtr, 0)
            ->run();
    }

    public function test_case0_skipsItemsWith0x14FlagSet()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $queueSize = 16;
        $pvmQueue = $this->alloc($queueSize * $sizeOfQueuedPvm);

        $dataEmptyStrAddress = $this->allocString('DATA EMPTY');
        $dirStrAddress = $this->allocString('\\DIR');

        $this->initUint32($this->addressOf('_var_queueBaseDir_8c157a80'), $dataEmptyStrAddress);

        // Pvm queue has 3 items
        $currentQueuedPvm = $pvmQueue;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe0001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe0002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, 0xcafe0003); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 0xcafe0004); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe0005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 1); // int loaded_0x14;
        
        $pvm1Dest = $this->alloc(4);
        $currentQueuedPvm += $sizeOfQueuedPvm;
        $this->initUint32($currentQueuedPvm + 0x00, $dirStrAddress); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe1002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, $pvm1Dest); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 2); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe1005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 0); // int loaded_0x14;

        $currentQueuedPvm += $sizeOfQueuedPvm;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe2001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe2002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, 0xcafe2003); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 0xcafe2004); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe2005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 0); // int loaded_0x14;

        $this->initUint32(
            $this->addressOf('_var_pvmQueueRear_8c157ac0'),
            $pvmQueue + 3 * $sizeOfQueuedPvm
        );

        $taskPtr = $this->alloc(0x20);
        // task->phase_0x08
        $this->initUint32($taskPtr + 0x08, 0);
        // task->queuedPvm_0x18 points to the first item in the queue
        $this->initUint32($taskPtr + 0x18, $pvmQueue);

        $sizeLocal = 0xffffd4;

        /// First iteration skipped

        // Second iteration

        $this->shouldCall('_strcmp')
            ->with($dataEmptyStrAddress, $dirStrAddress)
            ->andReturn(1);

        $this->shouldWriteTo('_var_queueBaseDir_8c157a80', $dirStrAddress);
        $this->shouldCall('_gdFsChangeDir')->with($dirStrAddress);

        $this->shouldCall('_gdFsOpen')
            ->with(0xcafe1002, 0)
            ->andReturn(0xf5f50000);

        // task->gdfs_0x0c = gdFsOpen(...)
        $this->shouldWrite($taskPtr + 0x0c, 0xf5f50000);

        $this->shouldCall('_gdFsGetFileSctSize')
            ->with(0xf5f50000, $sizeLocal)
            ->do(function (...$params) use ($sizeLocal) {
                $this->writeUInt32($sizeLocal, 0, U32::of(0x100));
            })
            ->andReturn(1);

        $this->shouldWriteTo('_var_queueBuffer_8c157a84', $this->addressOf('_var_texbuf_8c277ca0'));

        $this->shouldCall('_gdFsRead')
            ->with(0xf5f50000, 0x100, $this->addressOf('_var_texbuf_8c277ca0'))
            ->andReturn(0); // GDD_ERR_OK

        $this->shouldCall('_gdFsClose')
            ->with(0xf5f50000);

        $this->shouldWrite($pvmQueue + 1 * $sizeOfQueuedPvm + 0x14, 1);

        $this->shouldCall('_syMalloc')->with(8)->andReturn(0xa110c001);
        $this->shouldWrite($pvm1Dest, 0xa110c001);

        $texname = $this->alloc(2 * 0x0c);
        $this->shouldCall('_syMalloc')->with(2 * 0x0c)->andReturn($texname);

        $this->shouldWrite($texname + 0x00 + 0x04, 0xcafe1005);
        $this->shouldWrite($texname + 0x0c + 0x04, 0xcafe1005);

        $this->shouldCall('_syMalloc')->with(2 * 0x1c)->andReturn(0xa110c002);

        $this->shouldCall('_njSetPvmTextureList')
            ->with(0xa110c001, $texname, 0xa110c002, 2);

        $this->shouldCall('_njLoadTexturePvmMemory')
            ->with($this->addressOf('_var_texbuf_8c277ca0'), 0xa110c001);   

        $this->shouldWrite($taskPtr + 0x18, $pvmQueue + 2 * $sizeOfQueuedPvm);
        $this->shouldWrite($taskPtr + 0x08, 0);
        // $this->shouldWrite($pvmQueue + 0x0c, 1);

        $this->singleCall('_taskLoadQueuedPvms_8c011b00')
            ->with($taskPtr, 0)
            ->run();
    }

    public function test_case0_breaksOnQueueRear()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $queueSize = 16;
        $pvmQueue = $this->alloc($queueSize * $sizeOfQueuedPvm);

        $dataEmptyStrAddress = $this->allocString('DATA EMPTY');
        $dirStrAddress = $this->allocString('\\DIR');

        $this->initUint32($this->addressOf('_var_queueBaseDir_8c157a80'), $dataEmptyStrAddress);

        // Pvm queue has 3 items
        $currentQueuedPvm = $pvmQueue;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe0001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe0002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, 0xcafe0003); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 0xcafe0004); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe0005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 1); // int loaded_0x14;
        
        $pvm1Dest = $this->alloc(4);
        $currentQueuedPvm += $sizeOfQueuedPvm;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe1001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe1002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, 0xcafe1003); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 0xcafe1004); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe1005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 1); // int loaded_0x14;

        $currentQueuedPvm += $sizeOfQueuedPvm;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe2001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe2002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, 0xcafe2003); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 0xcafe2004); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe2005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 1); // int loaded_0x14;

        $this->initUint32(
            $this->addressOf('_var_pvmQueueRear_8c157ac0'),
            $pvmQueue + 3 * $sizeOfQueuedPvm
        );

        $this->initUint32($this->addressOf('_var_pvmQueue_8c157abc'), 0xbaadf00d);

        $this->initUint32($this->addressOf('_var_loadRetryNeeded_8c157a88'), 1);

        $taskPtr = $this->alloc(0x20);
        // task->phase_0x08
        $this->initUint32($taskPtr + 0x08, 0);
        // task->queuedPvm_0x18 points to the first item in the queue
        $this->initUint32($taskPtr + 0x18, $pvmQueue);

        $sizeLocal = 0xffffd4;

        $this->shouldWrite($taskPtr + 0x18, 0xbaadf00d);
        $this->shouldWriteTo('_var_loadRetryNeeded_8c157a88', 0);
        $this->shouldWriteStringTo('_var_queueBaseDir_8c157a80', 'DATA EMPTY');

        $this->singleCall('_taskLoadQueuedPvms_8c011b00')
            ->with($taskPtr, 0)
            ->run();
    }

    public function test_case0_breaksOnQueueRearAndFreeTask()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $queueSize = 16;
        $pvmQueue = $this->alloc($queueSize * $sizeOfQueuedPvm);

        $dataEmptyStrAddress = $this->allocString('DATA EMPTY');
        $dirStrAddress = $this->allocString('\\DIR');

        $this->initUint32($this->addressOf('_var_queueBaseDir_8c157a80'), $dataEmptyStrAddress);

        // Pvm queue has 3 items
        $currentQueuedPvm = $pvmQueue;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe0001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe0002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, 0xcafe0003); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 0xcafe0004); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe0005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 1); // int loaded_0x14;
        
        $pvm1Dest = $this->alloc(4);
        $currentQueuedPvm += $sizeOfQueuedPvm;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe1001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe1002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, 0xcafe1003); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 0xcafe1004); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe1005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 1); // int loaded_0x14;

        $currentQueuedPvm += $sizeOfQueuedPvm;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe2001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe2002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, 0xcafe2003); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 0xcafe2004); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe2005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 1); // int loaded_0x14;

        $this->initUint32(
            $this->addressOf('_var_pvmQueueRear_8c157ac0'),
            $pvmQueue + 3 * $sizeOfQueuedPvm
        );

        $this->initUint32($this->addressOf('_var_pvmQueue_8c157abc'), 0xbaadf00d);

        $this->initUint32($this->addressOf('_var_loadRetryNeeded_8c157a88'), 0);

        $taskPtr = $this->alloc(0x20);
        // task->phase_0x08
        $this->initUint32($taskPtr + 0x08, 0);
        // task->queuedPvm_0x18 points to the first item in the queue
        $this->initUint32($taskPtr + 0x18, $pvmQueue);

        $sizeLocal = 0xffffd4;

        $this->shouldWriteTo('_var_pvmQueueIsIdle_8c157ac8', 1);
        $this->shouldCall('_TaskUninstall_8c014b66')->with($taskPtr);

        $this->singleCall('_taskLoadQueuedPvms_8c011b00')
            ->with($taskPtr, 0)
            ->run();
    }

    public function test_case1_gdfsStatComplete()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $queueSize = 16;
        $pvmQueue = $this->alloc($queueSize * $sizeOfQueuedPvm);
        $this->initUint32($this->addressOf('_var_pvmQueue_8c157abc'), $pvmQueue);

        $dataEmptyStrAddress = $this->allocString('DATA EMPTY');
        $dirStrAddress = $this->allocString('\\DIR');

        $this->initUint32($this->addressOf('_var_queueBaseDir_8c157a80'), $dataEmptyStrAddress);
        $this->initUint32($this->addressOf('_var_queueBuffer_8c157a84'), $this->addressOf('_var_texbuf_8c277ca0'));

        // Pvm queue has 1 item
        $currentQueuedPvm = $pvmQueue;
        $this->initUint32($currentQueuedPvm + 0x00, 0xcafe0001); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe0002); // char* filename;
        $texlistPtr = $this->alloc(4);
        $this->initUint32($currentQueuedPvm + 0x08, $texlistPtr); // void** field_0x08;
        $this->initUint32($currentQueuedPvm + 0x0c, 3); // int count_0x0c;
        $this->initUint32($currentQueuedPvm + 0x10, 0xcafe0005); // int attr_0x10;
        $this->initUint32($currentQueuedPvm + 0x14, 1); // int loaded_0x14;

        $taskPtr = $this->alloc(0x20);
        // task->phase_0x08
        $this->initUint32($taskPtr + 0x08, 1);
        // task->gdfs_0x0c
        $this->initUint32($taskPtr + 0x0c, 0xbebacafe);
        // task->queuedPvm_0x18 points to the first item in the queue
        $this->initUint32($taskPtr + 0x18, $pvmQueue);

        $this->shouldCall('_gdFsGetStat')
            ->with(0xbebacafe)
            ->andReturn(1); // GDD_STAT_COMPLETE
        $this->shouldCall('_gdFsClose')->with(0xbebacafe);
        $this->shouldWrite($pvmQueue + 0x14, 1);

        $this->shouldCall('_syMalloc')->with(8)->andReturn(0xa110c001);
        $this->shouldWrite($texlistPtr, 0xa110c001);

        $texname = $this->alloc(3 * 0x0c);
        $this->shouldCall('_syMalloc')->with(3 * 0x0c)->andReturn($texname);
        $this->shouldWrite($texname + 0 * 0x0c + 4, 0xcafe0005);
        $this->shouldWrite($texname + 1 * 0x0c + 4, 0xcafe0005);
        $this->shouldWrite($texname + 2 * 0x0c + 4, 0xcafe0005);

        $this->shouldCall('_syMalloc')->with(3 * 0x1c)->andReturn(0xa110c002);

        $this->shouldCall('_njSetPvmTextureList')
            ->with(0xa110c001, $texname, 0xa110c002, 3);

        $this->shouldCall('_njLoadTexturePvmMemory')
            ->with($this->addressOf('_var_texbuf_8c277ca0'), 0xa110c001);

        $this->shouldWrite($taskPtr + 0x18, $pvmQueue + 1 * $sizeOfQueuedPvm);
        $this->shouldWrite($taskPtr + 0x08, 0);

        $texname = $this->alloc(2 * 0x0c);

        //$this->shouldWrite($taskPtr + 0x18, $pvmQueue + $sizeOfQueuedPvm);
        //$this->shouldWrite($taskPtr + 0x08, 0);

        $this->singleCall('_taskLoadQueuedPvms_8c011b00')
            ->with($taskPtr, 0)
            ->run();
    }

    public function test_case1_gdfsStatRead_gdfsFsTransReady()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $queueSize = 16;
        $pvmQueue = $this->alloc($queueSize * $sizeOfQueuedPvm);
        $this->initUint32($this->addressOf('_var_pvmQueue_8c157abc'), $pvmQueue);

        $dataEmptyStrAddress = $this->allocString('DATA EMPTY');
        $dirStrAddress = $this->allocString('\\DIR');

        $this->initUint32($this->addressOf('_var_queueBaseDir_8c157a80'), $dataEmptyStrAddress);
        $this->initUint32($this->addressOf('_var_queueBuffer_8c157a84'), $this->addressOf('_var_texbuf_8c277ca0'));

        $taskPtr = $this->alloc(0x20);
        // task->phase_0x08
        $this->initUint32($taskPtr + 0x08, 1);
        // task->gdfs_0x0c
        $this->initUint32($taskPtr + 0x0c, 0xbebacafe);
        // task->queuedPvm_0x18 points to the first item in the queue
        $this->initUint32($taskPtr + 0x18, $pvmQueue);

        $this->shouldCall('_gdFsGetStat')
            ->with(0xbebacafe)
            ->andReturn(2); // GDD_STAT_READ
        $this->shouldCall('_gdFsGetTransStat')
            ->with(0xbebacafe)
            ->andReturn(0); // GDD_FS_TRANS_READY
        $this->shouldCall('_gdFsTrans32')
            ->with(0xbebacafe, 2048, $this->addressOf('_var_texbuf_8c277ca0'));

        $this->singleCall('_taskLoadQueuedPvms_8c011b00')
            ->with($taskPtr, 0)
            ->run();
    }

    public function test_case1_gdfsStatRead_gdfsFsTransBusy()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $queueSize = 16;
        $pvmQueue = $this->alloc($queueSize * $sizeOfQueuedPvm);
        $this->initUint32($this->addressOf('_var_pvmQueue_8c157abc'), $pvmQueue);

        $dataEmptyStrAddress = $this->allocString('DATA EMPTY');
        $dirStrAddress = $this->allocString('\\DIR');

        $this->initUint32($this->addressOf('_var_queueBaseDir_8c157a80'), $dataEmptyStrAddress);
        $this->initUint32($this->addressOf('_var_queueBuffer_8c157a84'), $this->addressOf('_var_texbuf_8c277ca0'));

        $taskPtr = $this->alloc(0x20);
        // task->phase_0x08
        $this->initUint32($taskPtr + 0x08, 1);
        // task->gdfs_0x0c
        $this->initUint32($taskPtr + 0x0c, 0xbebacafe);
        // task->queuedPvm_0x18 points to the first item in the queue
        $this->initUint32($taskPtr + 0x18, $pvmQueue);

        $this->shouldCall('_gdFsGetStat')
            ->with(0xbebacafe)
            ->andReturn(2); // GDD_STAT_READ
        $this->shouldCall('_gdFsGetTransStat')
            ->with(0xbebacafe)
            ->andReturn(1); // GDD_FS_TRANS_BUSY

        $this->singleCall('_taskLoadQueuedPvms_8c011b00')
            ->with($taskPtr, 0)
            ->run();
    }

    public function test_case1_gdfsStatBusy()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $queueSize = 16;
        $pvmQueue = $this->alloc($queueSize * $sizeOfQueuedPvm);
        $this->initUint32($this->addressOf('_var_pvmQueue_8c157abc'), $pvmQueue);

        $dataEmptyStrAddress = $this->allocString('DATA EMPTY');
        $dirStrAddress = $this->allocString('\\DIR');

        $this->initUint32($this->addressOf('_var_queueBaseDir_8c157a80'), $dataEmptyStrAddress);
        $this->initUint32($this->addressOf('_var_queueBuffer_8c157a84'), $this->addressOf('_var_texbuf_8c277ca0'));

        $currentQueuedPvm = $pvmQueue;
        $pvm1Dest = $this->alloc(4);
        $this->initUint32($pvm1Dest, 0xcafe1000);
        $this->initUint32($currentQueuedPvm + 0x00, $dirStrAddress); // char* basedir;
        $this->initUint32($currentQueuedPvm + 0x04, 0xcafe0002); // char* filename;
        $this->initUint32($currentQueuedPvm + 0x08, $pvm1Dest); // void** dest;
        $this->initUint32($currentQueuedPvm + 0x0c, 0); // int count_0x0c;

        $taskPtr = $this->alloc(0x20);
        // task->phase_0x08
        $this->initUint32($taskPtr + 0x08, 1);
        // task->gdfs_0x0c
        $this->initUint32($taskPtr + 0x0c, 0xbebacafe);
        // task->queuedPvm_0x18 points to the first item in the queue
        $this->initUint32($taskPtr + 0x18, $pvmQueue);

        $this->shouldCall('_gdFsGetStat')
            ->with(0xbebacafe)
            ->andReturn(4); // GDD_STAT_BUSY
        $this->shouldCall('_gdFsClose')
            ->with(0xbebacafe);
    
        $this->shouldWriteTo('_var_loadRetryNeeded_8c157a88', 1);
        $this->shouldWrite($taskPtr + 0x18, $pvmQueue + $sizeOfQueuedPvm);
        $this->shouldWrite($taskPtr + 0x08, 0);

        $this->singleCall('_taskLoadQueuedPvms_8c011b00')
            ->with($taskPtr, 0)
            ->run();
    }

    public function test_case0_bigFileGetsItsOwnBufferAndFreesItAfterLoad()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $pvmQueue = $this->alloc(16 * $sizeOfQueuedPvm);

        $dirStrAddress = $this->allocString('\\DIR');
        $this->initUint32($this->addressOf('_var_queueBaseDir_8c157a80'), $dirStrAddress);

        $pvm1Texlist = $this->alloc(4);
        $this->initUint32($pvmQueue + 0x00, $dirStrAddress); // char* basedir;
        $this->initUint32($pvmQueue + 0x04, 0xcafe0002); // char* filename;
        $this->initUint32($pvmQueue + 0x08, $pvm1Texlist); // void** texlist_0x08;
        $this->initUint32($pvmQueue + 0x0c, 2); // int count_0x0c;
        $this->initUint32($pvmQueue + 0x10, 0xcafe0005); // int attr_0x10;
        $this->initUint32($pvmQueue + 0x14, 0); // int loaded_0x14;

        $this->initUint32(
            $this->addressOf('_var_pvmQueueRear_8c157ac0'),
            $pvmQueue + 1 * $sizeOfQueuedPvm
        );

        $taskPtr = $this->alloc(0x20);
        $this->initUint32($taskPtr + 0x08, 0);
        $this->initUint32($taskPtr + 0x18, $pvmQueue);

        $sizeLocal = 0xffffd4;

        $this->call('_taskLoadQueuedPvms_8c011b00')->with($taskPtr, 0);

        // Already in the item's basedir, so no gdFsChangeDir.
        $this->shouldCall('_strcmp')
            ->with($dirStrAddress, $dirStrAddress)
            ->andReturn(0);

        $this->shouldCall('_gdFsOpen')
            ->with(0xcafe0002, 0)
            ->andReturn(0xf5f50000);
        $this->shouldWrite($taskPtr + 0x0c, 0xf5f50000);

        $this->shouldCall('_gdFsGetFileSctSize')
            ->with(0xf5f50000, $sizeLocal)
            ->do(function (...$params) use ($sizeLocal) {
                $this->writeUInt32($sizeLocal, 0, U32::of(0x101));
            })
            ->andReturn(1);

        // Over BIG_FILE_SECTORS, so the file gets a buffer of its own rather
        // than the shared var_texbuf_8c277ca0.
        $this->shouldCall('_syMalloc')
            ->with(0x101 * 2048)
            ->andReturn(0xbebacafe);
        $this->shouldWriteTo('_var_queueBuffer_8c157a84', 0xbebacafe);

        $this->shouldCall('_gdFsRead')
            ->with(0xf5f50000, 0x101, 0xbebacafe)
            ->andReturn(0); // GDD_ERR_OK

        $this->shouldCall('_gdFsClose')
            ->with(0xf5f50000);
        $this->shouldWrite($pvmQueue + 0x14, 1);

        $this->shouldCall('_syMalloc')->with(8)->andReturn(0xa110c001);
        $this->shouldWrite($pvm1Texlist, 0xa110c001);

        $texname = $this->alloc(2 * 0x0c);
        $this->shouldCall('_syMalloc')->with(2 * 0x0c)->andReturn($texname);
        $this->shouldWrite($texname + 0x00 + 0x04, 0xcafe0005);
        $this->shouldWrite($texname + 0x0c + 0x04, 0xcafe0005);

        $this->shouldCall('_syMalloc')->with(2 * 0x1c)->andReturn(0xa110c002);

        $this->shouldCall('_njSetPvmTextureList')
            ->with(0xa110c001, $texname, 0xa110c002, 2);

        $this->shouldCall('_njLoadTexturePvmMemory')
            ->with(0xbebacafe, 0xa110c001);

        $this->shouldCall('_syFree')->with(0xbebacafe);

        $this->shouldWrite($taskPtr + 0x18, $pvmQueue + 1 * $sizeOfQueuedPvm);
        $this->shouldWrite($taskPtr + 0x08, 0);
    }

    public function test_case1_errorPathFreesTheOwnBufferAndAdvancesPastTheCurrentItem()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $pvmQueue = $this->alloc(16 * $sizeOfQueuedPvm);
        $this->initUint32($this->addressOf('_var_pvmQueue_8c157abc'), $pvmQueue);

        $this->initUint32($this->addressOf('_var_queueBuffer_8c157a84'), 0xbebacafe);

        $taskPtr = $this->alloc(0x20);
        $this->initUint32($taskPtr + 0x08, 1);
        $this->initUint32($taskPtr + 0x0c, 0xf5f50000);
        $this->initUint32($taskPtr + 0x18, $pvmQueue + 2 * $sizeOfQueuedPvm);

        $this->call('_taskLoadQueuedPvms_8c011b00')->with($taskPtr, 0);

        $this->shouldCall('_gdFsGetStat')
            ->with(0xf5f50000)
            ->andReturn(4); // GDD_STAT_BUSY

        $this->shouldCall('_gdFsClose')
            ->with(0xf5f50000);

        // Its own buffer, so it is released -- once, unlike the Nj loader.
        $this->shouldCall('_syFree')->with(0xbebacafe);

        $this->shouldWriteTo('_var_loadRetryNeeded_8c157a88', 1);
        $this->shouldWrite($taskPtr + 0x18, $pvmQueue + 3 * $sizeOfQueuedPvm);
        $this->shouldWrite($taskPtr + 0x08, 0);
    }

    public function test_nocase()
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 0);
        $this->resolveImports();

        $sizeOfQueuedPvm = 0x18;
        $queueSize = 16;
        $pvmQueue = $this->alloc($queueSize * $sizeOfQueuedPvm);
        $this->initUint32($this->addressOf('_var_pvmQueue_8c157abc'), $pvmQueue);

        $taskPtr = $this->alloc(0x20);
        // task->phase_0x08
        $this->initUint32($taskPtr + 0x08, 2);

        $this->singleCall('_taskLoadQueuedPvms_8c011b00')
            ->with($taskPtr, 0)
            ->run();
    }

    public function test_case0_failedReadZeroesTwoBytesWhileChecksumFailed()
    {
        // NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS: 13107 / 32768 * 50 = 19
        $this->readFailsWhileChecksumFailed(13107);
        $this->shouldCall('__modls')->with(19, 10)->using(new RiroCallingConvention())->andReturn(9);
        $this->shouldWriteByte($this->addressOf('_var_texbuf_8c277ca0') + 19, 0);
        $this->shouldWriteByte($this->addressOf('_var_texbuf_8c277ca0') + 20, 0);
        $this->failsCurrentItem();
    }

    public function test_case0_failedReadLeavesTheBufferOnAMultipleOfTen()
    {
        // NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS: 6554 / 32768 * 50 = 10
        $this->readFailsWhileChecksumFailed(6554);
        $this->shouldCall('__modls')->with(10, 10)->using(new RiroCallingConvention())->andReturn(0);
        $this->failsCurrentItem();
    }

    private $pvmQueue;
    private $taskPtr;

    private function readFailsWhileChecksumFailed(int $rand): void
    {
        $this->rellocate('_const_dataEmpty_8c04ef04', $this->allocString('DATA EMPTY'));
        $this->initUint32($this->addressOf('_var_8c173cac'), 1);
        $this->resolveImports();

        $this->pvmQueue = $this->alloc(0x18);
        $dirStrAddress = $this->allocString('\\DIR');
        $this->initUint32($this->addressOf('_var_queueBaseDir_8c157a80'), $dirStrAddress);
        $this->initUint32($this->pvmQueue + 0x00, $dirStrAddress);
        $this->initUint32($this->pvmQueue + 0x04, 0xcafe0002);
        $this->initUint32($this->pvmQueue + 0x14, 0);
        $this->initUint32($this->addressOf('_var_pvmQueueRear_8c157ac0'), $this->pvmQueue + 0x18);

        $this->taskPtr = $this->alloc(0x20);
        $this->initUint32($this->taskPtr + 0x08, 0);
        $this->initUint32($this->taskPtr + 0x18, $this->pvmQueue);

        $sizeLocal = 0xffffd4;

        $this->call('_taskLoadQueuedPvms_8c011b00')->with($this->taskPtr, 0);

        $this->shouldCall('_strcmp')->with($dirStrAddress, $dirStrAddress)->andReturn(0);
        $this->shouldCall('_gdFsOpen')->with(0xcafe0002, 0)->andReturn(0xf5f50000);
        $this->shouldWrite($this->taskPtr + 0x0c, 0xf5f50000);
        $this->shouldCall('_gdFsGetFileSctSize')
            ->with(0xf5f50000, $sizeLocal)
            ->do(function (...$params) use ($sizeLocal) {
                $this->writeUInt32($sizeLocal, 0, U32::of(0x100));
            })
            ->andReturn(1);
        $this->shouldWriteTo('_var_queueBuffer_8c157a84', $this->addressOf('_var_texbuf_8c277ca0'));
        $this->shouldCall('_gdFsRead')
            ->with(0xf5f50000, 0x100, $this->addressOf('_var_texbuf_8c277ca0'))
            ->andReturn(-1);
        $this->shouldCall('_rand')->andReturn($rand);
    }

    private function failsCurrentItem(): void
    {
        $this->shouldWriteTo('_var_loadRetryNeeded_8c157a88', 1);
        $this->shouldWrite($this->taskPtr + 0x18, $this->pvmQueue + 0x18);
        $this->shouldWrite($this->taskPtr + 0x08, 0);
    }

    private function resolveImports()
    {
        $this->setSize('_var_texbuf_8c277ca0', 0x80800);

        // Functions
        $this->setSize('_gdFsClose', 4);
        $this->setSize('_TaskUninstall_8c014b66', 4);
        $this->setSize('_syMalloc', 4);
        $this->setSize('_gsFsGetFileSctSize', 4);
    }

    protected function isAsmObject(): bool
    {
        return str_contains($this->objectFile, '/asm/');
    }
};
