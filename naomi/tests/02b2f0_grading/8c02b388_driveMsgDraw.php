<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_RUN_PASSED_SPRITE: a passed run draws the common sprite 2 at
 * (160, 160). NAOMI_CHANGE_DRIVE_MSG_QUAD_ATTR: attribute 0x0a8f.
 * NAOMI_CHANGE_LATE_DRAIN: either way, the late banner blinks while set.
 */

return new class extends TestCase {
    private function resolveSymbols(): void {
        $this->setSize('_var_markTexlist_8c1bc418', 4);
        $this->setSize('_njSetTexture', 4);
        $this->setSize('_njQuadTextureStart', 4);
        $this->setSize('_njSetQuadTextureG', 4);
        $this->setSize('_njQuadTextureEnd', 4);
        $this->setSize('_SpriteDraw_8c014f54', 4);
        $this->setSize('_var_menuState_8c1bc7a8', 0x80);
    }

    private function initFloat(int $addr, float $value): void {
        $this->initUint32($addr, unpack('L', pack('f', $value))[1]);
    }

    private function makeSlot(int $index, int $ids, int $glyphCount, float $x, int $holdFrames): void {
        $base = $this->addressOf('_var_driveMsgQueue_8c228564') + $index * 0x18;
        $this->initUint32($base + 0x04, $ids);
        $this->initFloat($base + 0x08, $x);
        $this->initUint32($base + 0x0c, $glyphCount);
        $this->initUint32($base + 0x14, $holdFrames);
    }

    public function test_runPassed_drawsSpriteOnly(): void {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x04, 1);

        $this->call('_driveMsgDraw_8c02b388')->with(0);

        $this->shouldCall('_SpriteDraw_8c014f54')->with(
            160.0, 160.0, -1.16, $this->addressOf('_var_menuState_8c1bc7a8'), 2
        );
        $this->shouldCall('_isLateBlinkOn_8c042cfc')->andReturn(0);
    }

    public function test_runPassed_late_blinksTheLateBanner(): void {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x04, 1);

        $this->call('_driveMsgDraw_8c02b388')->with(0);

        $this->shouldCall('_SpriteDraw_8c014f54')->with(
            160.0, 160.0, -1.16, $this->addressOf('_var_menuState_8c1bc7a8'), 2
        );
        $this->shouldCall('_isLateBlinkOn_8c042cfc')->andReturn(1);
        $this->shouldCall('_GradeDrawLateBlink_8c042c94');
    }

    // var_runState_8c2285c4.runPassed_0x04 == 0: draws the HUD normally. Slots 0 and 2 are active
    // (holdFrames != 0); 1 and 3 are idle and skipped. Each active slot's
    // row is drawn 32.0 apart starting at y=192.0, regardless of which
    // slots are skipped in between.
    public function test_normalDraw_drawsActiveSlotsOnly(): void {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x04, 0);

        $texlist = $this->alloc(4);
        $this->initUint32($this->addressOf('_var_markTexlist_8c1bc418'), $texlist);

        $ids0 = $this->alloc(4);
        $ids2 = $this->alloc(4);
        $this->makeSlot(0, $ids0, 3, 10.0, 5);
        $this->makeSlot(1, 0, 0, 0.0, 0); // idle
        $this->makeSlot(2, $ids2, 7, 20.0, 60);
        $this->makeSlot(3, 0, 0, 0.0, 0); // idle

        $this->call('_driveMsgDraw_8c02b388')->with(0);

        $this->shouldCall('_njSetTexture')->with($texlist);
        $this->shouldCall('_njQuadTextureStart')->with(1);
        $this->shouldCall('_njSetQuadTextureG')->with(0x0a8f, 0xffffffff);
        $this->shouldCall('_drawMsgGlyphRow_8c02b2f0')->with(10.0, 192.0, $ids0, 3);
        $this->shouldCall('_drawMsgGlyphRow_8c02b2f0')->with(20.0, 128.0, $ids2, 7);
        $this->shouldCall('_njQuadTextureEnd');
        $this->shouldCall('_isLateBlinkOn_8c042cfc')->andReturn(0);
    }
};
