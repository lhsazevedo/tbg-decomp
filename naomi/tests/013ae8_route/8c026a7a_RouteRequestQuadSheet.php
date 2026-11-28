<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_QUAD_SPRITE_SHEETS
return new class extends TestCase {
    public function test_queues_the_textures_and_entries(): void
    {
        $this->resolveSymbols();
        $sheet = $this->alloc(0x0c);
        $texlist = $this->alloc(0x08);
        $texnames = $this->alloc(0x18);
        $names = $this->alloc(0x08);
        $this->initUint32($names + 0, 0x8c400000);
        $this->initUint32($names + 4, 0x8c400010);

        $datFile = $this->allocString('sheet.bin');

        $this->call('_RouteRequestQuadSheet_8c026a7a')->with($sheet, $names, $datFile, 2);

        $this->shouldCall('_syMalloc')->with(0x08)->andReturn($texlist);
        $this->shouldWriteLong($sheet + 0x00, $texlist);
        $this->shouldCall('_syMalloc')->with(0x18)->andReturn($texnames);
        $this->shouldWriteLong($sheet + 0x04, $texnames);
        $this->shouldWriteLong($texlist + 0x00, $texnames);
        $this->shouldWriteLong($texlist + 0x04, 2);
        $this->shouldCall('_njSetTextureName')->with($texnames, 0x8c400000, 0, 0);
        $this->shouldCall('_njSetTextureName')->with($texnames + 0x0c, 0x8c400010, 0, 0);
        $this->shouldCall('_AsqRequestTexlist_8c01181c')->with('\\SYSTEM', $texlist);
        $this->shouldCall('_AsqRequestDat_8c011182')->with('\\SYSTEM', $datFile, $sheet + 0x08);
        $this->shouldReturn(1);
    }

    public function test_fails_without_a_texlist(): void
    {
        $this->resolveSymbols();
        $sheet = $this->alloc(0x0c);

        $this->call('_RouteRequestQuadSheet_8c026a7a')->with($sheet, 0, 0, 2);

        $this->shouldCall('_syMalloc')->with(0x08)->andReturn(0);
        $this->shouldWriteLong($sheet + 0x00, 0);
        $this->shouldReturn(0);
    }

    public function test_fails_without_the_names(): void
    {
        $this->resolveSymbols();
        $sheet = $this->alloc(0x0c);
        $texlist = $this->alloc(0x08);

        $this->call('_RouteRequestQuadSheet_8c026a7a')->with($sheet, 0, 0, 2);

        $this->shouldCall('_syMalloc')->with(0x08)->andReturn($texlist);
        $this->shouldWriteLong($sheet + 0x00, $texlist);
        $this->shouldCall('_syMalloc')->with(0x18)->andReturn(0);
        $this->shouldWriteLong($sheet + 0x04, 0);
        $this->shouldReturn(0);
    }

    private function resolveSymbols(): void
    {
        $this->setSize('_syMalloc', 4);
        $this->setSize('_njSetTextureName', 4);
        $this->setSize('_AsqRequestTexlist_8c01181c', 4);
        $this->setSize('_AsqRequestDat_8c011182', 4);
    }
};
