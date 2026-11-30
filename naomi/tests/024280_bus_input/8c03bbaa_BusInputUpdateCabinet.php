<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_BUS_CONTROLS: BusInputUpdate_8c0246b2 on the cabinet's
// pedals. The rest points are the axis ranges' min + 16 (accel 0x30, brake
// 0x20); auto drive mode leaves the signal switches alone.
return new class extends TestCase {
    private int $bus;

    private function setup(): void
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3cc);
        $this->setSize('_var_runState_8c2285c4', 0x9c);
        $this->setSize('_var_driveMode_8c1bb8c8', 4);
        $this->setSize('_CabinetVibStart_8c0242f4', 4);

        $this->initUint32($this->addressOf('_var_driveMode_8c1bb8c8'), 1);

        $this->bus = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initUint32($this->bus + 0x2e0, 0); // engine off
        $this->initUint32($this->bus + 0x2ec, 0xdeadbeef);
        $this->initUint32($this->bus + 0x080, 0x10); // blinker
        $this->initUint32($this->bus + 0x334, 1); // lane target search done
    }

    private function shouldGetRanges(): void
    {
        $accel = $this->allocStruct(4);
        $this->initUint8($accel->address + 0, 0xe0);
        $this->initUint8($accel->address + 1, 0x20);
        $this->initUint8($accel->address + 2, 0x80);
        $this->initUint8($accel->address + 3, 0);

        $brake = $this->allocStruct(4);
        $this->initUint8($brake->address + 0, 0xd0);
        $this->initUint8($brake->address + 1, 0x10);
        $this->initUint8($brake->address + 2, 0x80);
        $this->initUint8($brake->address + 3, 0);

        $this->shouldCall('_CabinetGetAxisRange_8c0249e4')->with(1)->andReturn($accel);
        $this->shouldCall('_CabinetGetAxisRange_8c0249e4')->with(2)->andReturn($brake);
        $this->shouldCall('_applyBrakingSfxCabinet_8c03bafc')->with(0xd0, 0x20);
    }

    public function test_engineOff_throttlePastHalfRest_starts(): void
    {
        $this->setup();

        $this->call('_BusInputUpdateCabinet_8c03bbaa');
        $this->shouldGetRanges();

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn(0x20);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(0x19);
        $this->shouldWriteLong($this->bus + 0x2ec, 0);
        $this->shouldWriteLong($this->bus + 0x2e0, 1);
        $this->shouldCall('_CabinetVibStart_8c0242f4')->with(1);
        $this->shouldCall('_updateGearSelector_8c0242ce');
        $this->shouldWriteLong($this->bus + 0x338, 2);
    }

    public function test_engineOff_throttleAtHalfRest_staysOff(): void
    {
        $this->setup();

        $this->call('_BusInputUpdateCabinet_8c03bbaa');
        $this->shouldGetRanges();

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn(0x20);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(0x18);
        $this->shouldCall('_updateGearSelector_8c0242ce');
        $this->shouldWriteLong($this->bus + 0x338, 2);
    }

    public function test_engineOff_brakePastRest_lightsBrake(): void
    {
        $this->setup();

        $this->call('_BusInputUpdateCabinet_8c03bbaa');
        $this->shouldGetRanges();

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn(0x21);
        $this->shouldWriteLong($this->bus + 0x080, 0x11);
        $this->shouldCall('_updateGearSelector_8c0242ce');
        $this->shouldWriteLong($this->bus + 0x338, 2);
    }
};
