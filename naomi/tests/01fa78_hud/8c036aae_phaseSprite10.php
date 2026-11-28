<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: prompt 10 on backdrop 1.
return new class extends TestCase {
    public function test_draws_prompt_10(): void
    {
        $overlay = $this->alloc(0x30);

        $this->call('_phaseSprite10_8c036aae')->with($overlay);

        $this->shouldCall('_drawOverlayBackdrop_8c03681e')->with(1);
        $this->shouldCall('_drawOverlaySprite_8c03676c')->with(0xfffff0, 10, 0.0, 0.0);
    }
};
