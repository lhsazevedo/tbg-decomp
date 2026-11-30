<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_BUS_CONTROLS: the cabinet's held switches 0x2000 (out
// of reverse) and 0x1000 (into reverse) move between gears 0 and 5, outside
// the attract demo; NAOMI_CHANGE_REVERSE_BEEP starts and stops the beep.
return new class extends TestCase {
    private function setup(int $driveMode, int $demo, int $gear): int {
        $this->initUint32($this->addressOf('_var_driveMode_8c1bb8c8'), $driveMode);
        $this->initUint32($this->addressOf('_var_isAttractDemo_8c1bb8d4'), $demo);
        $gearAddr = $this->addressOf('_var_busState_8c1bb9d0') + 0x2f4;
        $this->initUint32($gearAddr, $gear);
        return $gearAddr;
    }

    public function test_autoMode_isIgnored(): void {
        $this->setup(1, 0, 5);

        $this->call('_updateGearSelector_8c0242ce');
    }

    public function test_attractDemo_isIgnored(): void {
        $this->setup(0, 1, 5);

        $this->call('_updateGearSelector_8c0242ce');
    }

    public function test_outOfReverse(): void {
        $gearAddr = $this->setup(0, 0, 5);

        $this->call('_updateGearSelector_8c0242ce');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(0, 0x2000)->andReturn(1);
        $this->shouldWriteLong($gearAddr, 0);
        $this->shouldCall('_DriveCueStopReverseBeep_8c0370c8');
    }

    public function test_intoReverse(): void {
        $gearAddr = $this->setup(0, 0, 0);

        $this->call('_updateGearSelector_8c0242ce');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(0, 0x2000)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(0, 0x1000)->andReturn(1);
        $this->shouldWriteLong($gearAddr, 5);
        $this->shouldCall('_DriveCueStartReverseBeep_8c0370e4');
    }

    // Out of reverse only from reverse.
    public function test_outOfReverse_inAForwardGear_triesIntoReverse(): void {
        $this->setup(0, 0, 3);

        $this->call('_updateGearSelector_8c0242ce');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(0, 0x2000)->andReturn(1);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(0, 0x1000)->andReturn(1);
    }

    // Into reverse only from gear 0.
    public function test_intoReverse_whileMoving_isIgnored(): void {
        $this->setup(0, 0, 2);

        $this->call('_updateGearSelector_8c0242ce');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(0, 0x2000)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(0, 0x1000)->andReturn(1);
    }
};
