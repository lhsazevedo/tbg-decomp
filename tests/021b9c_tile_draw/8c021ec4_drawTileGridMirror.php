<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

/*
 * drawTileGridMirror_8c021ec4(int width, int height): the mirror-render twin of
 * drawTileGrid_8c021b9c -- reachable only via the function-pointer literal
 * enqueueTask_8c0221d0 pushes to RenderQueueDraw2_8c022420(1, ...), never called
 * directly, so it stays private (exported under UNIT_TESTING only). Same
 * visible-window/Easy-Simple-Easy-Easy structure; its Simple-light block
 * reads var_mirrorSimpleLightDir_8c2264e4 instead of var_simpleLightDir_8c2264d8.
 */
return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3cc);
        $this->setSize('_njControl3D', 4);
        $this->setSize('_njCnkSetEasyLight', 4);
        $this->setSize('_var_drawCamera_8c226558', 4);
        $this->setSize('_njSetTexture', 4);
        $this->setSize('_njSetCamera', 4);
        $this->setSize('_njCnkSetEasyLightIntensity', 4);
        $this->setSize('_njCnkSetEasyLightColor', 4);
        $this->setSize('_njCnkEasyDrawObject', 4);
        $this->setSize('_njCnkSetSimpleLight', 4);
        $this->setSize('_njCnkSetSimpleLightIntensity', 4);
        $this->setSize('_njCnkSetSimpleLightColor', 4);
        $this->setSize('_njCnkSimpleDrawObject', 4);
        $this->setSize('__divls', 4);
        // Signed division (dividend R1, divisor R0) -- UInt::div() is unsigned.
        $this->onCall('__divls', function () {
            $dividend = $this->getRegister(1)->signedValue();
            $divisor = $this->getRegister(0)->signedValue();
            $this->setRegister(0, new U32(intdiv($dividend, $divisor) & 0xffffffff));
        });
    }

    /** Raw uint32 bits of a float, for initUint32. */
    private function f(float $v): int
    {
        return unpack('L', pack('f', $v))[1];
    }

    private function seedVector(string $symbol, float $x, float $y, float $z): void
    {
        $base = $this->addressOf($symbol);
        $this->initUint32($base + 0, $this->f($x));
        $this->initUint32($base + 4, $this->f($y));
        $this->initUint32($base + 8, $this->f($z));
    }

    private function seedLightGlobals(): void
    {
        $this->seedVector('_var_easyLightDir_8c226538', 1.0, 2.0, 3.0);
        $this->initUint32($this->addressOf('_var_easyLightIntensity_8c226544') + 0, $this->f(4.0));
        $this->initUint32($this->addressOf('_var_easyLightIntensity_8c226544') + 4, $this->f(5.0));
        $this->seedVector('_var_easyLightColor_8c22654c', 6.0, 7.0, 8.0);
        $this->seedVector('_var_mirrorSimpleLightDir_8c2264e4', 9.0, 10.0, 11.0);
        $this->initUint32($this->addressOf('_var_simpleLightIntensity_8c2264f0') + 0, $this->f(12.0));
        $this->initUint32($this->addressOf('_var_simpleLightIntensity_8c2264f0') + 4, $this->f(13.0));
        $this->seedVector('_var_simpleLightColor_8c2264f8', 14.0, 15.0, 16.0);
        $this->initUint32($this->addressOf('_var_drawCamera_8c226558'), 0x87654321);
    }

    private function assertEasyDraw(int $texlist, int $njDest): void
    {
        $camera = 0x87654321;
        $this->shouldCall('_njSetCamera')->with($camera);
        $this->shouldCall('_njCnkSetEasyLight')->with(1.0, 2.0, 3.0);
        $this->shouldCall('_njCnkSetEasyLightIntensity')->with(4.0, 5.0);
        $this->shouldCall('_njCnkSetEasyLightColor')->with(6.0, 7.0, 8.0);
        $this->shouldCall('_njSetTexture')->with($texlist);
        $this->shouldCall('_njCnkEasyDrawObject')->with($njDest);
    }

    private function assertSimpleDraw(int $texlist, int $njDest): void
    {
        $camera = 0x87654321;
        $this->shouldCall('_njSetCamera')->with($camera);
        $this->shouldCall('_njCnkSetSimpleLight')->with(9.0, 10.0, 11.0);
        $this->shouldCall('_njCnkSetSimpleLightIntensity')->with(12.0, 13.0);
        $this->shouldCall('_njCnkSetSimpleLightColor')->with(14.0, 15.0, 16.0);
        $this->shouldCall('_njSetTexture')->with($texlist);
        $this->shouldCall('_njCnkSimpleDrawObject')->with($njDest);
    }

    /** Allocates a LoadedModel {texlist, njDest} and returns its address. */
    private function allocSlot(int $texlist, int $njDest): int
    {
        $addr = $this->alloc(8);
        $this->initUint32($addr + 0, $texlist);
        $this->initUint32($addr + 4, $njDest);
        return $addr;
    }

    public function test_single_tile_draws_all_four_layers(): void
    {
        $this->resolveSymbols();
        $this->seedLightGlobals();

        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x2fc, $this->f(0.0));
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x304, $this->f(0.0));
        $this->initUint32($this->addressOf('_var_tileDrawRadius_8c226508'), 0);
        $this->initUint32($this->addressOf('_var_tileDrawSpan_8c226504'), 0);

        $slots = $this->addressOf('_var_tileLayerSlots_8c226520');
        $slot0 = $this->allocSlot(0x1000, 0x2000);
        $slot1 = $this->allocSlot(0x1001, 0x2001);
        $slot2 = $this->allocSlot(0x1002, 0x2002);
        $slot3 = $this->allocSlot(0x1003, 0x2003);
        $this->initUint32($slots + 0 * 4, $slot0);
        $this->initUint32($slots + 1 * 4, $slot1);
        $this->initUint32($slots + 2 * 4, $slot2);
        $this->initUint32($slots + 3 * 4, $slot3);

        $this->call('_drawTileGridMirror_8c021ec4')->with(1, 1);

        $this->shouldCall('__divls');
        $this->shouldCall('__divls');
        $this->shouldCall('_njControl3D')->with(0x2500);

        $this->assertEasyDraw(0x1000, 0x2000);
        $this->assertSimpleDraw(0x1001, 0x2001);
        $this->assertEasyDraw(0x1002, 0x2002);
        $this->assertEasyDraw(0x1003, 0x2003);

        $this->shouldCall('_njControl3D')->with(0x100);
    }

    public function test_null_slots_are_skipped(): void
    {
        $this->resolveSymbols();
        $this->seedLightGlobals();

        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x2fc, $this->f(0.0));
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x304, $this->f(0.0));
        $this->initUint32($this->addressOf('_var_tileDrawRadius_8c226508'), 0);
        $this->initUint32($this->addressOf('_var_tileDrawSpan_8c226504'), 0);

        $slots = $this->addressOf('_var_tileLayerSlots_8c226520');
        $slot0 = $this->allocSlot(0, 0);
        $slot1 = $this->allocSlot(0, 0);
        $slot2 = $this->allocSlot(0, 0);
        $slot3 = $this->allocSlot(0, 0);
        $this->initUint32($slots + 0 * 4, $slot0);
        $this->initUint32($slots + 1 * 4, $slot1);
        $this->initUint32($slots + 2 * 4, $slot2);
        $this->initUint32($slots + 3 * 4, $slot3);

        $this->call('_drawTileGridMirror_8c021ec4')->with(1, 1);

        $this->shouldCall('__divls');
        $this->shouldCall('__divls');
        $this->shouldCall('_njControl3D')->with(0x2500);
        $this->shouldCall('_njControl3D')->with(0x100);
    }

    /** Allocates a zeroed width*height LoadedModel grid and returns its address. */
    private function allocGrid(int $tiles): int
    {
        $addr = $this->alloc($tiles * 8);
        for ($i = 0; $i < $tiles * 2; $i++) {
            $this->initUint32($addr + $i * 4, 0);
        }
        return $addr;
    }

    /** The window is a fixed 3x3 around the bus, not var_tileDrawRadius/Span. */
    public function test_window_ignores_draw_radius_and_span(): void
    {
        $this->resolveSymbols();
        $this->seedLightGlobals();

        // Bus on tile (col 2, row 2) of a 4x4 grid.
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x2fc, $this->f(300.0));
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x304, $this->f(300.0));
        $this->initUint32($this->addressOf('_var_tileDrawRadius_8c226508'), 0);
        $this->initUint32($this->addressOf('_var_tileDrawSpan_8c226504'), 0);

        $slots = $this->addressOf('_var_tileLayerSlots_8c226520');
        for ($layer = 0; $layer < 4; $layer++) {
            $this->initUint32($slots + $layer * 4, $this->allocGrid(16));
        }
        // Only tile (col 1, row 1) of layer 0 is loaded.
        $grid0 = $this->allocGrid(16);
        $this->initUint32($grid0 + 5 * 8 + 0, 0x1000);
        $this->initUint32($grid0 + 5 * 8 + 4, 0x2000);
        $this->initUint32($slots + 0, $grid0);

        $this->call('_drawTileGridMirror_8c021ec4')->with(4, 4);

        $this->shouldCall('__divls');
        $this->shouldCall('__divls');
        $this->shouldCall('_njControl3D')->with(0x2500);
        $this->assertEasyDraw(0x1000, 0x2000);
        $this->shouldCall('_njControl3D')->with(0x100);
    }
};
