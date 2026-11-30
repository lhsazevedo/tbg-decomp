<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: until the stop is announced, prompt 2 and the
// announce switch's lamp; once it is, the lamps go off, once.
return new class extends TestCase {
    private const REF = 0xfffff0;

    private function setup(int $requested, int $flags): int
    {
        $this->setSize('_var_driveCueState_8c2264b8', 0x20);
        $this->initUint32($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c, $requested);
        $overlay = $this->alloc(0x30);
        $this->initUint32($overlay, $flags);
        return $overlay;
    }

    public function test_not_announced(): void
    {
        $overlay = $this->setup(0, 0);

        $this->call('_phaseAnnounce_8c036950')->with($overlay);

        $this->shouldCall('_drawOverlayBackdrop_8c03681e')->with(1);
        $this->shouldCall('_drawOverlaySprite_8c03676c')->with(self::REF, 2, 0.0, 0.0);
        $this->shouldCall('_blinkLamp_8c03684c')->with($overlay + 0x1c, 8);
    }

    public function test_announced(): void
    {
        $overlay = $this->setup(1, 0);

        $this->call('_phaseAnnounce_8c036950')->with($overlay);

        $this->shouldCall('_CabinetSetLamps_8c024560')->with(0, 1);
        $this->shouldWriteLong($overlay, 1);
    }

    public function test_announced_already_handled(): void
    {
        $overlay = $this->setup(1, 1);

        $this->call('_phaseAnnounce_8c036950')->with($overlay);
    }
};
