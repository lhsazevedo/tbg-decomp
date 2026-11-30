<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_BUS_CONTROLS: applyThrottle_8c024320 on the cabinet's
// accelerator (CabinetGetAxis_8c024c26(1)), read twice, against (max, min). With max 255
// and min the DC deadzone it is the DC function, so these are its cases.
return new class extends TestCase {
    private int $trigger;
    private int $deadzone;

    private function resolveSymbols(): void {
        $this->setSize('_var_busState_8c1bb9d0', 0x3c8);
        $this->setSize('_var_cameraMode_8c227d9c', 4);
        $this->setSize('_var_runState_8c2285c4', 0x9c);
        $this->setSize('_var_midiHandles_8c0fcd28', 4 * 8);
        $this->setSize('_sdMidiPlay', 4);
        $this->setSize('_njSin', 4);
        $this->setSize('_asinf', 4);

        // Same bytes as $bus + 0x2e4; the asm reads the field both ways.
    }

    private function initFloat(int $addr, float $value): void {
        $this->initUint32($addr, unpack('L', pack('f', $value))[1]);
    }

    private function setup(
        int $trigger,
        int $deadzone,
        int $gear,
        float $speed,
        int $rampAngle,
        int $mirrorLevel = 0
    ): int {
        $this->resolveSymbols();
        $this->trigger = $trigger;
        $this->deadzone = $deadzone;
        $this->initUint32($this->addressOf('_var_cameraMode_8c227d9c'), $mirrorLevel);
        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x88, 0xdeadbeef);

        $bus = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initUint32($bus + 0x2f4, $gear);
        $this->initFloat($bus + 0x27c, $speed);
        $this->initUint32($bus + 0x2e4, $rampAngle);

        $midiHandle = 0xcafe0900;
        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28'), $midiHandle);
        return $bus;
    }

    // Trigger within the deadzone: coasts. No downshift since gear 1's
    // decayed speed (0.19975) stays above gear 0's top speed (0.0926).
    public function test_coasting_noDownshift(): void {
        $bus = $this->setup(0, 0, 1, 0.2, 999);

        $this->call('_applyThrottleCabinet_8c03b816')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);

        $this->shouldWriteFloat($bus + 0x27c, 0.19975000619888306);
        $this->shouldWriteFloat($bus + 0x2e8, 4622.7861328125);
        $this->shouldCall('_asinf')->with(4622.7861328125 / 6000.0)->andReturn(0.0);
        $this->shouldWriteLong($bus + 0x2e4, 0);
    }

    // Trigger past its deadzone but asking for less than the engine has
    // already wound up to: treated as coasting even though the trigger is
    // technically pressed.
    public function test_belowCurrentRamp_treatedAsCoasting(): void {
        $bus = $this->setup(200, 50, 1, 0.2, 99999);

        $this->call('_applyThrottleCabinet_8c03b816')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);

        $this->shouldWriteFloat($bus + 0x27c, 0.19975000619888306);
        $this->shouldWriteFloat($bus + 0x2e8, 4622.7861328125);
        $this->shouldCall('_asinf')->with(4622.7861328125 / 6000.0)->andReturn(0.0);
        $this->shouldWriteLong($bus + 0x2e4, 0);
    }

    // Coasting with a low enough speed to drop below gear 1's top speed:
    // downshifts to gear 0, plays the shift cue (mirror level 0 -> note
    // 0x26), and derives the needle from the new gear.
    public function test_coasting_downshifts(): void {
        $bus = $this->setup(0, 0, 2, 0.05, 999, 0);

        $this->call('_applyThrottleCabinet_8c03b816')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);

        $this->shouldWriteFloat($bus + 0x27c, 0.04975000023841858);
        $this->shouldCall('_sdMidiPlay')->with(0xcafe0900, 1, 0x26, 0);
        $this->shouldWriteLong($bus + 0x2f4, 1);
        $this->shouldWriteFloat($bus + 0x2e8, 1151.357177734375);
        $this->shouldCall('_asinf')->with(1151.357177734375 / 6000.0)->andReturn(0.0);
        $this->shouldWriteLong($bus + 0x2e4, 0);
    }

    // Same downshift, but mirror level >= 2 selects the other shift-cue note.
    public function test_coasting_downshift_altNoteWhenMirrorLevelHigh(): void {
        $bus = $this->setup(0, 0, 2, 0.05, 999, 2);

        $this->call('_applyThrottleCabinet_8c03b816')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);

        $this->shouldWriteFloat($bus + 0x27c, 0.04975000023841858);
        $this->shouldCall('_sdMidiPlay')->with(0xcafe0900, 1, 0x25, 0);
        $this->shouldWriteLong($bus + 0x2f4, 1);
        $this->shouldWriteFloat($bus + 0x2e8, 1151.357177734375);
        $this->shouldCall('_asinf')->with(1151.357177734375 / 6000.0)->andReturn(0.0);
        $this->shouldWriteLong($bus + 0x2e4, 0);
    }

    // Accelerating in gear 1, but the resulting speed stays under gear 1's
    // top speed: no upshift, no shared-tail needle recompute.
    public function test_accelerating_noUpshift(): void {
        $bus = $this->setup(200, 50, 1, 0.0, 100);

        $this->call('_applyThrottleCabinet_8c03b816')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);

        $this->shouldWriteLong($bus + 0x2e4, 236);
        $this->shouldCall('_njSin')->with(236)->andReturn(0.5);
        $this->shouldWriteFloat($bus + 0x2e8, 3000.0);
        $this->shouldWriteFloat($bus + 0x27c, 0.12962962687015533);
    }

    // Accelerating in gear 1 with enough speed to clear gear 1's top speed:
    // upshifts to gear 2, plays the shift cue, and the shared tail
    // recomputes the needle from the new gear.
    public function test_accelerating_upshifts(): void {
        $bus = $this->setup(200, 50, 1, 0.0, 100);

        $this->call('_applyThrottleCabinet_8c03b816')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);

        $this->shouldWriteLong($bus + 0x2e4, 236);
        $this->shouldCall('_njSin')->with(236)->andReturn(0.9);
        $this->shouldWriteFloat($bus + 0x2e8, 5400.0);
        $this->shouldWriteFloat($bus + 0x27c, 0.23333331942558289);
        $this->shouldCall('_sdMidiPlay')->with(0xcafe0900, 1, 0x26, 0);
        $this->shouldWriteLong($bus + 0x2f4, 2);
        $this->shouldWriteFloat($bus + 0x2e8, 3600.0);
        $this->shouldCall('_asinf')->with(0.6000000238418579)->andReturn(0.0);
        $this->shouldWriteLong($bus + 0x2e4, 0);
    }

    // Accelerating out of gear 0 specifically: var_runState_8c2285c4.firstUpshift_0x88 is set to 1 on
    // the first upshift out of gear 0.
    public function test_accelerating_upshiftFromGearZero_setsFirstShiftFlag(): void {
        $bus = $this->setup(200, 50, 0, 0.0, 0);

        $this->call('_applyThrottleCabinet_8c03b816')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);

        $this->shouldWriteLong($bus + 0x2e4, 546);
        $this->shouldCall('_njSin')->with(546)->andReturn(0.9);
        $this->shouldWriteFloat($bus + 0x2e8, 5400.0);
        $this->shouldWriteFloat($bus + 0x27c, 0.11666665971279144);
        $this->shouldCall('_sdMidiPlay')->with(0xcafe0900, 1, 0x26, 0);
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x88, 1);
        $this->shouldWriteLong($bus + 0x2f4, 1);
        $this->shouldWriteFloat($bus + 0x2e8, 2700.0);
        $this->shouldCall('_asinf')->with(2700.0 / 6000.0)->andReturn(0.0);
        $this->shouldWriteLong($bus + 0x2e4, 0);
    }

    // Accelerating at the top gear (4): speed exceeding the top gear's max
    // just gets clamped to it -- no shift, no needle recompute, no gear
    // write at all.
    public function test_accelerating_topGear_clampsSpeed(): void {
        $bus = $this->setup(255, 0, 4, 0.0, 5000);

        $this->call('_applyThrottleCabinet_8c03b816')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($this->trigger);

        $this->shouldWriteLong($bus + 0x2e4, 5034);
        $this->shouldCall('_njSin')->with(5034)->andReturn(1.05);
        $this->shouldWriteFloat($bus + 0x2e8, 6300.0);
        $this->shouldWriteFloat($bus + 0x27c, 0.680555522441864);
        $this->shouldWriteFloat($bus + 0x27c, 0.6481481194496155);
    }
};
