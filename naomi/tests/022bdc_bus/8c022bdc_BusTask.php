<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

if (!function_exists('f32')) {
    function f32(float $value): float
    {
        return unpack('f', pack('f', $value))[1];
    }
}

if (!function_exists('fdec')) {
    function fdec(float $value) {
        return unpack('L', pack('f', $value))[1];
    }
}

/*
 * NAOMI_CHANGE_ARCADE_BUS_CONTROLS (driving, doors open, speed 0, no line
 * following) and NAOMI_CHANGE_DEMO_BUS_CAMERA (boarding in the demo play
 * mode). The rest of the frame is the DC test's simplest path.
 */
return new class extends TestCase {
    private int $base;
    private int $ang;
    private int $midiHandle0 = 0xcafe0800;
    private int $midiHandle1 = 0xcafe0900;

    public function test_cabinetSwitchesDriveTheBus(): void
    {
        $this->setUpFrame(1, 0, 0);
        $this->initUint32($this->base + 0x3c0, 2); // doorState: open

        $this->startFrame();

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 4)->andReturn(1);
        $this->shouldWriteLong($this->base + 0x3c4, 1);
        $this->shouldCall('_sdMidiPlay')->with($this->midiHandle0, 1, 0x1e, 0);
        $this->shouldWriteLong($this->base + 0x3c0, 3);

        $this->shouldCall('_BusInputUpdateCabinet_8c03bbaa');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 8)->andReturn(1);
        $this->shouldWriteLong($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c, 1);

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 2)->andReturn(1);
        $this->shouldCall('_sdMidiPlay')->with($this->midiHandle0, 1, 0x19, 0);

        $this->freeSteering();
        $this->endFrame('_BusCameraUpdate_8c025078');
    }

    public function test_theAttractDemoKeepsThePad(): void
    {
        $this->setUpFrame(1, 0, 1);
        $this->initUint32($this->base + 0x3c0, 2); // doorState: open
        $this->initUint32($this->addressOf('_var_peripherals_8c1ba35c') + 0x10, 0x4); // PDD_DGT_TA

        $this->startFrame();

        $this->shouldWriteLong($this->base + 0x3c4, 1);
        $this->shouldCall('_sdMidiPlay')->with($this->midiHandle0, 1, 0x1e, 0);
        $this->shouldWriteLong($this->base + 0x3c0, 3);

        $this->shouldCall('_BusInputUpdate_8c0246b2');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 8)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 2)->andReturn(0);

        $this->freeSteering();
        $this->endFrame('_BusCameraUpdate_8c025078');
    }

    public function test_demoTakesTheBusCameraWhileFlagged(): void
    {
        $this->setUpFrame(0, 2, 1);
        $this->initUint32($this->addressOf('_var_8c1d9094'), 1);

        $this->startFrame();
        $this->endFrame('_BusCameraUpdate_8c025078');
    }

    public function test_demoTakesTheCinematicCameraOtherwise(): void
    {
        $this->setUpFrame(0, 2, 1);
        $this->initUint32($this->addressOf('_var_8c1d9094'), 0);

        $this->startFrame();
        $this->endFrame('_CinematicUpdateCamera_8c025906');
    }

    private function setUpFrame(int $driveState, int $playMode, int $isAttractDemo): void
    {
        $this->resolveSymbols();

        $this->base = $this->addressOf('_var_busState_8c1bb9d0');
        for ($off = 0; $off < 0x3cc; $off += 4) {
            $this->initUint32($this->base + $off, 0);
        }
        $this->initUint32($this->base + 0x2b4, $driveState);
        $this->initUint32($this->base + 0x278, fdec(0.6));

        $this->initUint32($this->addressOf('_var_currentCourse_8c1bb868') + 0x04, 0xcafe0100);
        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28'), $this->midiHandle0);
        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28') + 4, $this->midiHandle1);
        $this->initUint32($this->addressOf('_var_peripherals_8c1ba35c') + 0x10, 0);
        $this->initUint32($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c, 0);
        $this->initUint32($this->addressOf('_var_driveMode_8c1bb8c8'), 0);
        $this->initUint32($this->addressOf('_var_timeOfDay_8c18ad20'), 0);
        $this->initUint32($this->addressOf('_var_playMode_8c1bb8d0'), $playMode);
        $this->initUint32($this->addressOf('_var_isAttractDemo_8c1bb8d4'), $isAttractDemo);
        $this->initUint32($this->addressOf('_var_playerBus_8c1bbd9c'), $this->base);
    }

    private function startFrame(): void
    {
        $this->call('_BusTask_8c022bdc')->with($this->alloc(4), $this->alloc(4));

        $this->shouldWriteLongTo('_var_activeGroundGrid_8c2264d4', 0xcafe0100);
        $this->shouldWriteLongTo('_var_wallHitBits_8c228660', 0);
        $this->shouldWriteLong($this->base + 0x080, 0);

        $acosResult = 0.8;
        $this->shouldCall('_acosf')->with(f32(0.6))->andReturn($acosResult);
        $this->ang = (int)(($acosResult * 65536.0) / 6.283184);
        $this->shouldWriteLong($this->base + 0x250, $this->ang);
    }

    /* var_driveMode == 0: free steering, at speed 0 the position stays put. */
    private function freeSteering(): void
    {
        $this->shouldCall('_njSin')->with($this->ang)->andReturn(0.5);
        $this->shouldCall('_njCos')->with($this->ang)->andReturn(0.25);
        $this->shouldWriteFloat($this->base + 0x0f4, 0.0);
        $this->shouldWriteFloat($this->base + 0x0fc, 0.0);
    }

    private function endFrame(string $camera): void
    {
        $this->shouldCall('_SndUpdateEngine_8c010c6e');

        $this->shouldWriteLong($this->base + 0x070, 0);
        $this->shouldWriteLong($this->base + 0x074, 0);
        $this->shouldWriteFloat($this->base + 0x280, 0.0);
        $this->shouldWriteFloat($this->base + 0x284, 0.0);
        $this->shouldWriteFloat($this->base + 0x288, 0.0);
        $this->shouldWriteFloat($this->base + 0x28c, 0.0);
        $this->shouldWriteLong($this->base + 0x078, 0);
        $this->shouldWriteLong($this->base + 0x07c, 0);

        $this->shouldWriteLong($this->base + 0x260, 0);
        $this->shouldCall('_sdMidiStop')->with($this->midiHandle1);

        $this->shouldCall('_VehicleModelPlace_8c020594')->with($this->base + 0x084, $this->base);
        $this->shouldCall($camera);
        $this->shouldCall('_BusCameraUpdateMirror_8c025604');
    }

    private function resolveSymbols(): void
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3cc);
        $this->setSize('_var_currentCourse_8c1bb868', 0x24);
        $this->setSize('_var_midiHandles_8c0fcd28', 0x20);
        $this->setSize('_var_activeGroundGrid_8c2264d4', 4);
        $this->setSize('_var_wallHitBits_8c228660', 4);
        $this->setSize('_acosf', 4);
        $this->setSize('_var_busDoorFrame_8c227db0', 4);
        $this->setSize('_var_busDoorLastFrame_8c227db4', 4);
        $this->setSize('_var_peripherals_8c1ba35c', 0x28);
        $this->setSize('_BusInputUpdate_8c0246b2', 4);
        $this->setSize('_BusInputUpdateCabinet_8c03bbaa', 4);
        $this->setSize('_CabinetGetSwitches_8c024c7e', 4);
        $this->setSize('_var_isAttractDemo_8c1bb8d4', 4);
        $this->setSize('_var_8c1d9094', 4);
        $this->setSize('_var_driveCueState_8c2264b8', 0x1c);
        $this->setSize('_var_driveMode_8c1bb8c8', 4);
        $this->setSize('_BusDriveFindLaneTarget_8c023e7e', 4);
        $this->setSize('_BusLineAdvance_8c02412c', 4);
        $this->setSize('_njSin', 4);
        $this->setSize('_njCos', 4);
        $this->setSize('_BusInputCapMirrorTraffic_8c024280', 4);
        $this->setSize('_GeomDistanceXZ_8c02081c', 4);
        $this->setSize('_SndUpdateEngine_8c010c6e', 4);
        $this->setSize('_BusDriveSampleGround_8c023938', 4);
        $this->setSize('_BusDriveApplyGround_8c023cba', 4);
        $this->setSize('_var_timeOfDay_8c18ad20', 4);
        $this->setSize('_var_playerBus_8c1bbd9c', 4);
        $this->setSize('_BusDrawFadeLights_8c028022', 4);
        $this->setSize('_sdMidiStop', 4);
        $this->setSize('_sdMidiPlay', 4);
        $this->setSize('_VehicleModelPlace_8c020594', 4);
        $this->setSize('_var_playMode_8c1bb8d0', 4);
        $this->setSize('_BusCameraUpdate_8c025078', 4);
        $this->setSize('_CinematicUpdateCamera_8c025906', 4);
        $this->setSize('_BusCameraUpdateMirror_8c025604', 4);
        $this->setSize('_var_runState_8c2285c4', 0x9c);
    }
};
