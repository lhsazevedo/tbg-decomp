<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_BUS_CONTROLS: applyBraking_8c024530 on the cabinet's
// brake (CabinetGetAxis_8c024c26(2)) against (max, min). With max 255 and min the DC
// deadzone it is the DC function, so these are its cases.
return new class extends TestCase {
    private int $trigger;
    private int $deadzone;

    private function resolveSymbols(): void {
        $this->setSize('_var_busState_8c1bb9d0', 0x3c8);
        $this->setSize('_var_runState_8c2285c4', 0x9c);
        $this->setSize('_asinf', 4);
    }

    private function initFloat(int $addr, float $value): void {
        $this->initUint32($addr, unpack('L', pack('f', $value))[1]);
    }

    private function setup(float $speed, int $gear, int $trigger, int $prevDeadzone, float $smoothedBrake): int {
        $this->resolveSymbols();
        $bus = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initFloat($bus + 0x27c, $speed);
        $this->initUint32($bus + 0x2f4, $gear);
        $this->trigger = $trigger;
        $this->deadzone = $prevDeadzone;
        $this->initFloat($this->addressOf('_var_runState_8c2285c4') + 0x90, $smoothedBrake);
        return $bus;
    }

    // No trigger delta (trigger == deadzone): brake amount is the constant
    // 0.002 baseline. Gear 0 never checks for a downshift.
    public function test_gearZero_noDelta_baselineBraking(): void {
        $bus = $this->setup(0.05, 0, 0, 0, 0.0);

        $this->call('_applyBrakingCabinet_8c03ba24')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);

        $this->shouldWriteFloat($bus + 0x27c, 0.04800000041723251);
        $this->shouldWriteFloat($bus + 0x2e8, 2221.71435546875);
        $this->shouldCall('_asinf')->with(2221.71435546875 / 6000.0)->andReturn(0.0);
        $this->shouldWriteLong($bus + 0x2e4, 0);
        $this->shouldWriteFloat($this->addressOf('_var_runState_8c2285c4') + 0x90, 0.0020000000949949026);
        $this->shouldWriteFloat($this->addressOf('_var_runState_8c2285c4') + 0x90, 0.0010000000474974513);
    }

    // Gear 2 with baseline braking: new speed (0.048) drops below gear 1's
    // top speed (init_gears_8c045638[1].upshiftSpeed_0x08 ~= 0.185), so it downshifts to
    // gear 1, and the needle values are derived from gear 1's row.
    public function test_downshift_whenBelowLowerGearTop(): void {
        $bus = $this->setup(0.05, 2, 0, 0, 0.0);

        $this->call('_applyBrakingCabinet_8c03ba24')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);

        $this->shouldWriteFloat($bus + 0x27c, 0.04800000041723251);
        $this->shouldWriteLong($bus + 0x2f4, 1);
        $this->shouldWriteFloat($bus + 0x2e8, 1110.857177734375);
        $this->shouldCall('_asinf')->with(1110.857177734375 / 6000.0)->andReturn(0.0);
        $this->shouldWriteLong($bus + 0x2e4, 0);
        $this->shouldWriteFloat($this->addressOf('_var_runState_8c2285c4') + 0x90, 0.0020000000949949026);
        $this->shouldWriteFloat($this->addressOf('_var_runState_8c2285c4') + 0x90, 0.0010000000474974513);
    }

    // Gear 1 with a high enough speed after braking: stays above gear 0's
    // top speed, so no downshift happens (no write to gear_0x2f4).
    public function test_noDownshift_whenAboveLowerGearTop(): void {
        $bus = $this->setup(0.15, 1, 0, 0, 0.0);

        $this->call('_applyBrakingCabinet_8c03ba24')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);

        $this->shouldWriteFloat($bus + 0x27c, 0.14800000190734863);
        $this->shouldWriteFloat($bus + 0x2e8, 3425.14306640625);
        $this->shouldCall('_asinf')->with(3425.14306640625 / 6000.0)->andReturn(0.0);
        $this->shouldWriteLong($bus + 0x2e4, 0);
        $this->shouldWriteFloat($this->addressOf('_var_runState_8c2285c4') + 0x90, 0.0020000000949949026);
        $this->shouldWriteFloat($this->addressOf('_var_runState_8c2285c4') + 0x90, 0.0010000000474974513);
    }

    // Trigger held all the way down (full delta) and a very low starting
    // speed: the quadratic term dominates enough to clamp speed to 0.
    public function test_heavyBraking_clampsSpeedToZero(): void {
        $bus = $this->setup(0.001, 0, 255, 0, 0.0);

        $this->call('_applyBrakingCabinet_8c03ba24')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);

        // Speed is stored unclamped first, then clamped to 0 in a separate
        // store when it went negative.
        $this->shouldWriteFloat($bus + 0x27c, -0.001020833384245634);
        $this->shouldWriteFloat($bus + 0x27c, 0.0);
        $this->shouldWriteFloat($bus + 0x2e8, 0.0);
        $this->shouldCall('_asinf')->with(0.0)->andReturn(0.0);
        $this->shouldWriteLong($bus + 0x2e4, 0);
        // The running average is also a raw store followed by the halved one.
        $this->shouldWriteFloat($this->addressOf('_var_runState_8c2285c4') + 0x90, 0.0020208333153277636);
        $this->shouldWriteFloat($this->addressOf('_var_runState_8c2285c4') + 0x90, 0.0010104166576638818);
    }
};
