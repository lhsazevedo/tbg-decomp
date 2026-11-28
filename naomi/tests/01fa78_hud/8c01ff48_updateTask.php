<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_RELINE_BUS: a nonzero low byte of markAudioCue_0x3b8 is the
// reline point being passed. NAOMI_CHANGE_HUD_OVERLAY: every popup also arms
// the overlay's arrow for its frames, and the cue sets the overlay's phase.
return new class extends TestCase {
    private function setup(): int
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3c8);
        $this->setSize('_var_runState_8c2285c4', 0x9c);
        $base = $this->addressOf('_var_hudState_8c22643c');

        for ($off = 0; $off < 0x40; $off += 4) {
            $this->initUint32($base + $off, 0);
        }
        for ($off = 0; $off < 0x3c8; $off += 4) {
            $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + $off, 0);
        }
        for ($off = 0; $off < 0x10; $off += 4) {
            $this->initUint32($this->addressOf('_var_hudMark_8c2264a8') + $off, 0);
        }
        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x0c, 0);

        return $base;
    }

    private function bus(int $offset, int $value): void
    {
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + $offset, $value);
    }

    private function expectTail(int $cue): void
    {
        $this->shouldWriteSymbolOffset('_var_hudMark_8c2264a8', 0x04, 0);
        $this->shouldWriteSymbolOffset('_var_hudState_8c22643c', 0x18, 1);
        $this->shouldCall('_setPhaseFromCue_8c036ace')->with($cue);
        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_drawHud_8c01fbac'), 0);
    }

    public function test_idle_frame_still_passes_the_cue(): void
    {
        $this->setup();

        $this->call('_updateTask_8c01ff48');

        $this->expectTail(0);
    }

    public function test_cue_low_byte_sets_the_reline_point(): void
    {
        $this->setup();
        $this->bus(0x3b8, 0x0205);

        $this->call('_updateTask_8c01ff48');

        $this->shouldWriteSymbolOffset('_var_hudMark_8c2264a8', 0x04, 0);
        $this->shouldWriteSymbolOffset('_var_hudState_8c22643c', 0x18, 1);
        $this->shouldWriteSymbolOffset('_var_hudState_8c22643c', 0x3c, 5);
        $this->shouldCall('_setPhaseFromCue_8c036ace')->with(0x0205);
        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_drawHud_8c01fbac'), 0);
    }

    public function test_wiper_popup_arms_the_arrow(): void
    {
        $this->setup();
        $this->bus(0x3b0, 0x30000);

        $this->call('_updateTask_8c01ff48');

        $this->shouldCall('_showMark_8c01fa78')->with(0x19, 300);
        $this->shouldCall('_setMarkArrowFrames_8c036aee')->with(300);
        $this->expectTail(0);
    }

    public function test_gear_popup_arms_the_arrow(): void
    {
        $this->setup();
        $this->bus(0x3b0, 0x80000);

        $this->call('_updateTask_8c01ff48');

        $this->shouldCall('_showMark_8c01fa78')->with(0x1d, 0xb4);
        $this->shouldCall('_setMarkArrowFrames_8c036aee')->with(0xb4);
        $this->shouldWriteSymbolOffset('_var_hudState_8c22643c', 0x34, 1);
        $this->expectTail(0);
    }

    public function test_lane_popup_arms_the_arrow(): void
    {
        $this->setup();
        $this->bus(0x3b8, 0x030000);

        $this->call('_updateTask_8c01ff48');

        $this->shouldCall('_showMark_8c01fa78')->with(0x21, 0x78);
        $this->shouldCall('_setMarkArrowFrames_8c036aee')->with(0x78);
        $this->shouldWriteSymbolOffset('_var_hudState_8c22643c', 0x38, 1);
        $this->shouldWriteSymbolOffset('_var_hudMark_8c2264a8', 0x0c, 0);
        $this->expectTail(0x030000);
    }
};
