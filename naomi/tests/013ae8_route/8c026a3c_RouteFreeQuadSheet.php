<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_QUAD_SPRITE_SHEETS
return new class extends TestCase {
    public function test_frees_a_loaded_sheet(): void
    {
        $this->resolveSymbols();
        $sheet = $this->makeSheet(0x8c300000, 0x8c300100, 0x8c300200);

        $this->call('_RouteFreeQuadSheet_8c026a3c')->with($sheet);

        $this->shouldCall('_njReleaseTexture')->with(0x8c300000);
        $this->shouldCall('_syFree')->with(0x8c300000);
        $this->shouldCall('_syFree')->with(0x8c300100);
        $this->shouldCall('_syFree')->with(0x8c300200);
        $this->expectCleared($sheet);
    }

    /** syFree still runs on the null texlist. */
    public function test_frees_an_empty_sheet(): void
    {
        $this->resolveSymbols();
        $sheet = $this->makeSheet(0, 0, 0);

        $this->call('_RouteFreeQuadSheet_8c026a3c')->with($sheet);

        $this->shouldCall('_syFree')->with(0);
        $this->expectCleared($sheet);
    }

    private function expectCleared(int $sheet): void
    {
        $this->shouldWriteLong($sheet + 0x00, 0);
        $this->shouldWriteLong($sheet + 0x04, 0);
        $this->shouldWriteLong($sheet + 0x08, 0);
    }

    private function makeSheet(int $texlist, int $texnames, int $data): int
    {
        $sheet = $this->alloc(0x0c);
        $this->initUint32($sheet + 0x00, $texlist);
        $this->initUint32($sheet + 0x04, $texnames);
        $this->initUint32($sheet + 0x08, $data);

        return $sheet;
    }

    private function resolveSymbols(): void
    {
        $this->setSize('_njReleaseTexture', 4);
        $this->setSize('_syFree', 4);
    }
};
