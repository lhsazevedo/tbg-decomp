<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;

/*
 * NAOMI_CHANGE_LATE_DRAIN: running late drains 023be8's CabinetGetLateDrain_8c0249ac() every
 * 30 frames and sets the late blink, cleared on time.
 * NAOMI_CHANGE_ARCADE_BUS_CONTROLS: full throttle is the pedal axis at 0xfa.
 * NAOMI_CHANGE_CABINET_VIB_PLAYER: hard braking plays pattern 2.
 * NAOMI_CHANGE_NO_BLOCKING_PENALTIES: no idle-start penalty; hasMoved is set
 * every frame. NAOMI_CHANGE_ANNOUNCE_RULE_ALWAYS: practice drills dock a
 * missed announcement too. NAOMI_CHANGE_SEGMENT_REFUND_SETTING: the
 * instruction bonus is CabinetGetSegmentRefund_8c0249b8(). NAOMI_CHANGE_ARCADE_PENALTIES: the
 * deltas.
 */
return new class extends TestCase {
    private function resolveSymbols(): int
    {
        $base = $this->addressOf('_var_runState_8c2285c4');

        $this->setSize('_var_busState_8c1bb9d0', 0x400);
        $busState = $this->addressOf('_var_busState_8c1bb9d0');
        $this->setSize('_var_driveMode_8c1bb8c8', 4);
        $this->setSize('_var_playerBus_8c1bbd9c', 4); // BusState*, allocated via alloc()
        $this->setSize('_var_playMode_8c1bb8d0', 4);
        $this->setSize('_var_practiceRules_8c226410', 4);
        $this->setSize('_var_driveCueState_8c2264b8', 0x1c);
        $this->setSize('_var_hudState_8c22643c', 0x3c);
        $this->setSize('_StopUpdateArrival_8c02ce48', 4);
        $this->setSize('_CabinetVibStart_8c0242f4', 4);
        $this->setSize('_CabinetSubtractTally_8c0246ea', 4);
        $this->setSize('_CabinetGetLateDrain_8c0249ac', 4);
        $this->setSize('_CabinetGetSegmentRefund_8c0249b8', 4);
        $this->setSize('_CabinetGetAxis_8c024c26', 4);

        return $base;
    }

    private function initFloat(int $address, float $value): void
    {
        $raw = unpack('L', pack('f', $value))[1];
        $this->initUint32($address, $raw);
    }

    // "Everything idle/off" baseline so only the behavior under test fires.
    private function baseline(int $base): int
    {
        $busState = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initUint32($busState + 0x25c, 0);
        $this->initUint32($busState + 0x268, 0);
        $this->initUint32($busState + 0x34c, 0);
        $this->initUint32($busState + 0x384, 0);
        $this->initUint32($busState + 0x2b4, 0); // bus_state, not "driving" (!=1)
        $this->initFloat($busState + 0x27c, 0.0); // speed
        $this->initUint32($busState + 0x258, 0); // ang
        $this->initUint32($busState + 0x3c0, 0); // bus_substate
        $this->initUint32($busState + 0x3c4, 0);

        $this->initUint32($base + 0x58, 0); // var_runState_8c2285c4.signalHeldFrames_0x58
        $this->initUint32($base + 0x5c, 1); // var_runState_8c2285c4.hasMoved_0x5c armed -- skip idle timer branch
        $this->initUint32($base + 0x60, 0); // var_runState_8c2285c4.startIdleFrames_0x60
        $this->initUint32($base + 0x64, 0); // var_runState_8c2285c4.crossingState_0x64
        $this->initUint32($base + 0x68, 0); // var_runState_8c2285c4.crossingStopTimer_0x68
        $this->initUint32($base + 0x6c, 0); // var_runState_8c2285c4.lane_0x6c
        $this->initUint32($this->addressOf('_var_prevLane_8c228684'), 0);

        $this->initFloat($this->addressOf('_var_frameSpeed_8c22866c'), 0.0);
        $this->initUint32($this->addressOf('_var_driveMode_8c1bb8c8'), 1); // skip speed*ang check

        $busPtr = $this->alloc(0x2b8);
        $this->initUint32($busPtr + 0x25c, 0);
        $this->initUint32($busPtr + 0x268, 0);
        $this->initUint32($this->addressOf('_var_playerBus_8c1bbd9c'), $busPtr);

        $this->initUint32($base + 0x84, 0); // var_runState_8c2285c4.fullThrottleLatch_0x84
        $this->initUint32($base + 0x88, 0); // var_runState_8c2285c4.firstUpshift_0x88, the "armed" flag
        $this->initUint32($base + 0x8c, 0); // var_runState_8c2285c4.fullThrottleFrames_0x8c
        $this->initUint32($base + 0x94, 0); // var_runState_8c2285c4.hardBrakeCooldown_0x94
        $this->initFloat($base + 0x90, 0.0); // var_runState_8c2285c4.brakeAverage_0x90
        $this->initUint32($base + 0x98, 0); // var_runState_8c2285c4.swerveCountdown_0x98
        $this->initUint32($base + 0x7c, 0); // var_runState_8c2285c4.instructionBonusPending_0x7c


        $this->initUint32($base + 0x54, 0); // var_runState_8c2285c4.heldSignalSide_0x54
        $this->initUint32($base + 0x4c, 0); // var_runState_8c2285c4.turnLaneLatch_0x4c

        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), 0);
        $this->initUint32($this->addressOf('_var_practiceRules_8c226410'), 0);
        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x20, 1);
        $this->initUint32(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 0);

        $this->initUint32($base + 0x18, 0); // var_runState_8c2285c4.runClock_0x18
        $this->initUint32($base + 0x14, 100); // var_runState_8c2285c4.scheduleTime_0x14: on time

        return $busPtr;
    }

    public function test_lane_signal_reset_when_lane_delta_negative_and_left_signal_on(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x6c, 4); // var_runState_8c2285c4.lane_0x6c
        $this->initUint32($this->addressOf('_var_prevLane_8c228684'), 10); // laneDelta = 4-10 < 0
        $this->initUint32($busPtr + 0x25c, 1); // left signal on

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($busPtr + 0x25c, 0);
        $this->shouldWriteLong($busPtr + 0x268, 0);
        $this->shouldWriteLong($base + 0x68, 0); // var_runState_8c2285c4.crossingStopTimer_0x68, reset
        $this->shouldWriteLong($base + 0x58, 1); // var_runState_8c2285c4.signalHeldFrames_0x58, signalSide_0x25c-unchanged counter

        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');

        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1); // var_runState_8c2285c4.runClock_0x18 incremented
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    public function test_lane_signal_untouched_when_delta_negative_and_right_signal_on(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x6c, 4);
        $this->initUint32($this->addressOf('_var_prevLane_8c228684'), 10); // laneDelta < 0
        $this->initUint32($busPtr + 0x25c, 2); // right signal on -- mismatched side, no reset

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0); // var_runState_8c2285c4.crossingStopTimer_0x68, reset
        $this->shouldWriteLong($base + 0x58, 1); // var_runState_8c2285c4.signalHeldFrames_0x58, signalSide_0x25c-unchanged counter

        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');

        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1); // var_runState_8c2285c4.runClock_0x18 incremented
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Crossing idle -> armed on entering the approach -> stopped, same frame
    public function test_crossing_stop_in_approach(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x64, 1); // var_runState_8c2285c4.crossingState_0x64 = 1
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x34c, 0x10000000); // crossing approach

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x64, 2); // armed
        $this->shouldWriteLong($base + 0x64, 5); // stopped
        $this->shouldWriteLong($base + 0x68, 0); // var_runState_8c2285c4.crossingStopTimer_0x68 reset

        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Armed, then left the approach without stopping: -30, back to idle.
    public function test_crossing_left_approach_without_stopping(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x64, 2); // var_runState_8c2285c4.crossingState_0x64 = 2

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldCall('_adjustPoints_8c02b464')->with(0x14, 0xffffffe2); // -30
        $this->shouldWriteLong($base + 0x64, 1); // idle
        $this->shouldWriteLong($base + 0x68, 0); // var_runState_8c2285c4.crossingStopTimer_0x68 reset

        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Armed and still rolling through the approach: no state change, stop
    // timer only reset.
    public function test_crossing_armed_while_moving(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x64, 2); // var_runState_8c2285c4.crossingState_0x64 = 2
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x34c, 0x10000000); // crossing approach
        $this->initFloat($this->addressOf('_var_frameSpeed_8c22866c'), 1.0); // moving

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0); // var_runState_8c2285c4.crossingStopTimer_0x68 reset (skipHoldTimer path)

        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Stopped, then out of the approach: back to idle.
    public function test_crossing_stopped_reverts_to_idle(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x64, 5); // var_runState_8c2285c4.crossingState_0x64 = 5

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x64, 1); // idle
        $this->shouldWriteLong($base + 0x68, 0); // var_runState_8c2285c4.crossingStopTimer_0x68 reset

        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Stationary on the tracks: crossingStopTimer_0x68 underflows, -50, and
    // the timer reloads to 0x78.
    public function test_crossing_stopped_on_tracks(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x34c, 0x20000000); // crossing tracks
        $this->initUint32($base + 0x68, 0); // var_runState_8c2285c4.crossingStopTimer_0x68 decrements to -1

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, -1);
        $this->shouldWriteLong($base + 0x68, 0x78);
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x15, 0xffffffce); // -50

        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Right-trigger (accelerator) armed and held past the threshold: penalty
    // and the latch is disarmed.
    public function test_right_trigger_held_too_long_applies_penalty(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x84, 1); // var_runState_8c2285c4.fullThrottleLatch_0x84 already armed
        $this->initUint32($base + 0x8c, 0xe); // var_runState_8c2285c4.fullThrottleFrames_0x8c, one away from tripping

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(0xfa);
        $this->shouldWriteLong($base + 0x8c, 0xf);
        $this->shouldWriteLong($base + 0x84, 0);
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x17, -10 & 0xffffffff);

        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Right-trigger newly armed (var_runState_8c2285c4.firstUpshift_0x88 set elsewhere) and already
    // held past the threshold: arms the latch immediately.
    public function test_right_trigger_newly_armed_and_already_held(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x88, 1); // var_runState_8c2285c4.firstUpshift_0x88, armed

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(0xfa);
        $this->shouldWriteLong($base + 0x84, 1); // var_runState_8c2285c4.fullThrottleLatch_0x84 armed
        $this->shouldWriteLong($base + 0x8c, 0); // var_runState_8c2285c4.fullThrottleFrames_0x8c reset
        $this->shouldWriteLong($base + 0x88, 0); // var_runState_8c2285c4.firstUpshift_0x88 cleared

        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Brake average past threshold and its cooldown expired: penalty, average
    // reset, and vibration.
    public function test_float_timer_expiry_applies_penalty_and_vibrates(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initFloat($base + 0x90, 0.5); // var_runState_8c2285c4.brakeAverage_0x90 > 0.01
        $this->initUint32($base + 0x94, 0); // var_runState_8c2285c4.hardBrakeCooldown_0x94 already expired

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0);

        $this->shouldCall('_adjustPoints_8c02b464')->with(0x18, -10 & 0xffffffff);
        $this->shouldWriteFloat($base + 0x90, 0.0);
        $this->shouldWriteLong($base + 0x94, 0x3c);
        $this->shouldCall('_CabinetVibStart_8c0242f4')->with(2);

        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Sharp/violent turn (speed * steering angle out of range) while driving:
    // penalty once the counter expires.
    public function test_sharp_turn_expiry_applies_penalty(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($this->addressOf('_var_driveMode_8c1bb8c8'), 0);
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x2b4, 1); // driving
        $this->initFloat($this->addressOf('_var_busState_8c1bb9d0') + 0x27c, 100.0); // speed
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x258, 100); // ang
        $this->initUint32($base + 0x98, 0); // var_runState_8c2285c4.swerveCountdown_0x98 decrements to -1

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0);

        $this->shouldWriteLong($base + 0x98, -1);
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x19, -10 & 0xffffffff);
        $this->shouldWriteLong($base + 0x98, 0x3c);

        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // No idle-start penalty: hasMoved is set even while stopped.
    public function test_idle_start_is_not_graded(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x5c, 0); // var_runState_8c2285c4.hasMoved_0x5c not yet set
        $this->initUint32($base + 0x60, 0x709); // var_runState_8c2285c4.startIdleFrames_0x60 one away from DC's limit

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0);
        $this->shouldWriteLong($base + 0x58, 1);

        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);
        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Message-box just closed (var_runState_8c2285c4.instructionBonusPending_0x7c is set): a small positive award.
    public function test_messagebox_closed_awards_points(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x7c, 1); // var_runState_8c2285c4.instructionBonusPending_0x7c
        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x20, 0); // route into the if-branch

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0);
        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');

        $this->shouldCall('_CabinetGetSegmentRefund_8c0249b8')->andReturn(25);
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x1e, 25);
        $this->shouldWriteLong($base + 0x7c, 0);

        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Bus stopped in the wrong substate while still moving: flat penalty.
    public function test_wrong_substate_while_moving_applies_penalty(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x20, 0); // route messagebox branch away
        $this->initUint32($this->addressOf('_var_busState_8c1bb9d0') + 0x3c0, 2); // bus_substate
        $this->initFloat($this->addressOf('_var_busState_8c1bb9d0') + 0x27c, 1.0); // moving

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0);
        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');

        $this->shouldCall('_adjustPoints_8c02b464')->with(0x21, -20 & 0xffffffff);
        $this->shouldWriteLong($this->addressOf('_var_busState_8c1bb9d0') + 0x3c4, 1);

        $this->shouldWriteLong($base + 0x18, 1);
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // playMode 1 (a course run) with the "ready" bit clear: the run-progress
    // countdown decrements and, once exhausted, applies a flat penalty and
    // returns without reaching the increment path.
    public function test_run_progress_countdown_expires_applies_penalty(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), 1);
        $this->initUint32($this->addressOf('_var_practiceRules_8c226410'), 0); // bit 0 clear -> messagebox branch too
        $this->initUint32($base + 0x18, 0); // var_runState_8c2285c4.runClock_0x18 decrements to -1

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0);
        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);

        $this->shouldWriteLong($base + 0x18, -1);
        $this->shouldWriteLong($base + 0x18, 0);
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x1d, 0xffffff38); // -200
    }

    // playMode 1 with the "ready" bit set: the countdown is skipped (falls
    // to the increment path) but bit 0 also routes around the messagebox
    // award/penalty branch.
    public function test_run_progress_countdown_skipped_when_ready(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), 1);
        $this->initUint32($this->addressOf('_var_practiceRules_8c226410'), 3); // bits 0 and 1 both set

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);

        $this->shouldWriteLong($base + 0x68, 0);
        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');

        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);

        $this->shouldWriteLong($base + 0x18, 1); // var_runState_8c2285c4.runClock_0x18 incremented (bit 1 set -> else branch)
        $this->shouldCall('_clearLateBlink_8c042d02');
    }

    // Late: every 30th frame past the schedule drains CabinetGetLateDrain_8c0249ac()'s points.
    public function test_late_drains_every_30_frames(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x18, 29); // var_runState_8c2285c4.runClock_0x18 -> 30
        $this->initUint32($base + 0x14, 0); // var_runState_8c2285c4.scheduleTime_0x14

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);
        $this->shouldWriteLong($base + 0x68, 0);
        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);

        $this->shouldWriteLong($base + 0x18, 30);
        $this->shouldCall('__modls')->with(30, 30)->using(new RiroCallingConvention())->andReturn(0);
        $this->shouldCall('_setLateBlink_8c042cf4');
        $this->shouldCall('_adjustPoints_8c02b464')->with(-1, -7 & 0xffffffff);
        $this->shouldCall('_CabinetSubtractTally_8c0246ea')->with(-7 & 0xffffffff);
    }

    public function test_late_between_drains_does_nothing(): void
    {
        $base = $this->resolveSymbols();
        $busPtr = $this->baseline($base);

        $this->initUint32($base + 0x18, 30); // var_runState_8c2285c4.runClock_0x18 -> 31
        $this->initUint32($base + 0x14, 0); // var_runState_8c2285c4.scheduleTime_0x14

        $this->call('_gradeFrame_8c02bcd8');

        $this->shouldCall('_CabinetGetLateDrain_8c0249ac')->andReturn(7);
        $this->shouldWriteLong($base + 0x68, 0);
        $this->shouldWriteLong($base + 0x58, 1);
        $this->shouldWriteLong($base + 0x5c, 1); // hasMoved_0x5c
        $this->shouldCall('_StopUpdateArrival_8c02ce48');
        $this->shouldCall('_adjustPoints_8c02b464')->with(0x20, -10 & 0xffffffff);
        $this->shouldWriteLong(($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c), 1);

        $this->shouldWriteLong($base + 0x18, 31);
        $this->shouldCall('__modls')->with(31, 30)->using(new RiroCallingConvention())->andReturn(1);
    }
};
