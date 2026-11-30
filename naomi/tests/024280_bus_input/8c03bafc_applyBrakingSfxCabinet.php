<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_BUS_CONTROLS: applyBrakingSfx_8c024606 on the cabinet's
// brake (CabinetGetAxis_8c024c26(2), read again past `min`) against (max, min): the
// peak is the press past min rescaled to 0..max. With max 255 and min the DC
// deadzone it is the DC function, so these are its cases.
return new class extends TestCase {
    private int $trigger;
    private int $deadzone;

    private function resolveSymbols(): void {
        $this->setSize('_var_midiHandles_8c0fcd28', 4 * 8);
        $this->setSize('_sdMidiPlay', 4);
        $this->setSize('__divls', 4);
        $this->onCall('__divls', function () {
            $this->setRegister(0, $this->getRegister(1)->div($this->getRegister(0)));
        });
    }

    private function setup(int $trigger, int $prevDeadzone, int $counter): int {
        $this->resolveSymbols();
        $this->trigger = $trigger;
        $this->deadzone = $prevDeadzone;
        $this->initUint32($this->addressOf('_var_brakePressPeak_8c227d8c'), $counter);

        $midiHandle = 0xcafe0900;
        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28'), $midiHandle);
        return $midiHandle;
    }

    // Trigger pressed past the deadzone from a fresh (0) counter: ratchets
    // up to the scaled travel distance. delta=90, target=(90*255)/245=93.
    public function test_triggerAdvancing_ratchetsCounterUp(): void {
        $this->setup(100, 10, 0);

        $this->call('_applyBrakingSfxCabinet_8c03bafc')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        if ($this->trigger > $this->deadzone) {
            $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        }

        $this->shouldCall('__divls');
        $this->shouldWriteLong($this->addressOf('_var_brakePressPeak_8c227d8c'), 93);
    }

    // Trigger past the deadzone, but the scaled travel distance (93) is not
    // past the counter's current value (200): no write happens.
    public function test_triggerAdvancing_belowCurrentCounter_noWrite(): void {
        $this->setup(100, 10, 200);

        $this->call('_applyBrakingSfxCabinet_8c03bafc')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        if ($this->trigger > $this->deadzone) {
            $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        }

        $this->shouldCall('__divls');
    }

    // Trigger at or under the deadzone with a zero counter: nothing to do.
    public function test_triggerReleased_zeroCounter_doesNothing(): void {
        $this->setup(5, 10, 0);

        $this->call('_applyBrakingSfxCabinet_8c03bafc')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        if ($this->trigger > $this->deadzone) {
            $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        }
    }

    // Trigger released with a nonzero counter under the 0x80 halfway point:
    // plays the high note (0x28) and resets the counter.
    public function test_triggerReleased_lowCounter_playsHighNote(): void {
        $midiHandle = $this->setup(5, 10, 0x7f);

        $this->call('_applyBrakingSfxCabinet_8c03bafc')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        if ($this->trigger > $this->deadzone) {
            $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        }

        $this->shouldCall('_sdMidiPlay')->with(
            $midiHandle,
            1,
            0x28,
            0
        );
        $this->shouldWriteLong($this->addressOf('_var_brakePressPeak_8c227d8c'), 0);
    }

    // Trigger released with a counter at/past the 0x80 halfway point: plays
    // the low note (0x27) and resets the counter.
    public function test_triggerReleased_highCounter_playsLowNote(): void {
        $midiHandle = $this->setup(5, 10, 0x80);

        $this->call('_applyBrakingSfxCabinet_8c03bafc')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        if ($this->trigger > $this->deadzone) {
            $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        }

        $this->shouldCall('_sdMidiPlay')->with(
            $midiHandle,
            1,
            0x27,
            0
        );
        $this->shouldWriteLong($this->addressOf('_var_brakePressPeak_8c227d8c'), 0);
    }

    // Trigger exactly at the deadzone (not past it) with a nonzero counter
    // behaves like "released".
    public function test_triggerAtDeadzone_isTreatedAsReleased(): void {
        $midiHandle = $this->setup(10, 10, 0x7f);

        $this->call('_applyBrakingSfxCabinet_8c03bafc')->with(255, $this->deadzone);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        if ($this->trigger > $this->deadzone) {
            $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($this->trigger);
        }

        $this->shouldCall('_sdMidiPlay')->with(
            $midiHandle,
            1,
            0x28,
            0
        );
        $this->shouldWriteLong($this->addressOf('_var_brakePressPeak_8c227d8c'), 0);
    }
};
