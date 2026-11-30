<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: the doors phase. Stopped with the doors open:
// prompt 0 and the door switch's lamp; stopped with them shut, before the bus
// first moves: prompt 1. The door switch turns the lamps off.
return new class extends TestCase {
    // &overlay: the phase's argument, spilled to its frame.
    private const REF = 0xffffec;

    private function setup(int $door, float $speed, int $moved): int
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3c8);
        $bus = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initUint32($bus + 0x3c0, $door);
        $this->initUint32($bus + 0x27c, unpack('L', pack('f', $speed))[1]);
        $overlay = $this->alloc(0x30);
        $this->initUint32($overlay + 0x04, $moved);
        return $overlay;
    }

    public function test_doors_open(): void
    {
        $overlay = $this->setup(2, 0.0, 0);

        $this->call('_phaseDoors_8c03688a')->with($overlay);

        $this->shouldCall('_drawOverlayBackdrop_8c03681e')->with(0);
        $this->shouldCall('_drawOverlaySprite_8c03676c')->with(self::REF, 0, 0.0, 0.0);
        $this->shouldCall('_blinkLamp_8c03684c')->with($overlay + 0x1c, 4);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 4)->andReturn(0);
    }

    public function test_doors_shut_before_moving(): void
    {
        $overlay = $this->setup(0, 0.0, 0);

        $this->call('_phaseDoors_8c03688a')->with($overlay);

        $this->shouldCall('_CabinetSetLamps_8c024560')->with(0, 1);
        $this->shouldCall('_drawOverlayBackdrop_8c03681e')->with(1);
        $this->shouldCall('_drawOverlaySprite_8c03676c')->with(self::REF, 1, 0.0, 0.0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 4)->andReturn(1);
        $this->shouldCall('_CabinetSetLamps_8c024560')->with(0, 1);
    }

    public function test_moving_marks_the_bus_moved(): void
    {
        $overlay = $this->setup(0, 0.5, 0);

        $this->call('_phaseDoors_8c03688a')->with($overlay);

        $this->shouldWriteLong($overlay + 0x04, 1);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 4)->andReturn(0);
    }
};
