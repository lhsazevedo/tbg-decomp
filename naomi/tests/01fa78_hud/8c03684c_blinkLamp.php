<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: a cabinet lamp on for 18 frames, off for 9.
return new class extends TestCase {
    private function blink(int $before): int
    {
        $frames = $this->alloc(4);
        $this->initUint32($frames, $before);

        $this->call('_blinkLamp_8c03684c')->with($frames, 4);

        return $frames;
    }

    public function test_on(): void
    {
        $frames = $this->blink(0);

        $this->shouldWriteLong($frames, 1);
        $this->shouldCall('_CabinetSetLamps_8c024560')->with(4, 0);
    }

    public function test_off(): void
    {
        $frames = $this->blink(20);

        $this->shouldWriteLong($frames, 21);
        $this->shouldCall('_CabinetSetLamps_8c024560')->with(~4 & 0xffffffff, 1);
    }

    public function test_wraps(): void
    {
        $frames = $this->blink(26);

        $this->shouldWriteLong($frames, 27);
        $this->shouldWriteLong($frames, 0);
    }
};
