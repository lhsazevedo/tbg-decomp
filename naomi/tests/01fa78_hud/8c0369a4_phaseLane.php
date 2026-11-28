<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: while junction A's lane field is below junction
// C's, prompt 4 with signalSide_0x25c 2, else prompt 3.
return new class extends TestCase {
    private const REF = 0xfffff0;

    private function setup(int $lane, int $target, int $signal): int
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3c8);
        $bus = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initUint32($bus + 0x358, $lane << 28);
        $this->initUint32($bus + 0x390, $target << 24);
        $this->initUint32($bus + 0x25c, $signal);
        return $this->alloc(0x30);
    }

    public function test_short_without_signal(): void
    {
        $overlay = $this->setup(1, 2, 2);

        $this->call('_phaseLane_8c0369a4')->with($overlay);

        $this->shouldCall('_drawOverlayBackdrop_8c03681e')->with(1);
        $this->shouldCall('_drawOverlaySprite_8c03676c')->with(self::REF, 4, 0.0, 0.0);
    }

    public function test_short_with_signal(): void
    {
        $overlay = $this->setup(1, 2, 0);

        $this->call('_phaseLane_8c0369a4')->with($overlay);

        $this->shouldCall('_drawOverlayBackdrop_8c03681e')->with(1);
        $this->shouldCall('_drawOverlaySprite_8c03676c')->with(self::REF, 3, 0.0, 0.0);
    }

    public function test_in_lane(): void
    {
        $overlay = $this->setup(2, 2, 2);

        $this->call('_phaseLane_8c0369a4')->with($overlay);
    }
};
