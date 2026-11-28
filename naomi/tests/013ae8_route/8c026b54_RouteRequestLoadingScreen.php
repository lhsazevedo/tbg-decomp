<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: the screen's one texture and its sheet.
return new class extends TestCase {
    public function test_queues_the_screen(): void
    {
        $this->setSize('_syMalloc', 4);
        $this->setSize('_njSetTextureName', 4);
        $this->setSize('_AsqRequestTexlist_8c01181c', 4);
        $this->setSize('_AsqRequestDat_8c011182', 4);

        $screen = $this->addressOf('_var_loadingScreen_8c1a7624');
        $texlist = $this->alloc(0x08);
        $texname = $this->alloc(0x0c);

        $this->call('_RouteRequestLoadingScreen_8c026b54');

        $this->shouldCall('_syMalloc')->with(0x08)->andReturn($texlist);
        $this->shouldWriteLong($screen + 0x04, $texlist);
        $this->shouldCall('_syMalloc')->with(0x0c)->andReturn($texname);
        $this->shouldWriteLong($screen + 0x08, $texname);
        $this->shouldWriteLong($texlist + 0x00, $texname);
        $this->shouldWriteLong($texlist + 0x04, 1);
        $this->shouldCall('_njSetTextureName')->with($texname, 'load_arcade.pvr', 0, 0);
        $this->shouldCall('_AsqRequestTexlist_8c01181c')->with('\\SYSTEM', $texlist);
        $this->shouldCall('_AsqRequestDat_8c011182')->with('\\SYSTEM', 'load_arcade.bin', $screen);
    }
};
