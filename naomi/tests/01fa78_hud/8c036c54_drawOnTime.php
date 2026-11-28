<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: sprite 11, with 12 for 20 frames of every 31.
return new class extends TestCase {
    private function draw(int $blink): int
    {
        $this->setSize('_var_8c1d8d8c', 12);
        $overlay = $this->alloc(0x30);
        $this->initUint32($overlay + 0x14, $blink);

        $this->call('_drawOnTime_8c036c54')->with($overlay);

        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -1.11, $this->addressOf('_var_8c1d8d8c'), 11);
        return $overlay;
    }

    public function test_on(): void
    {
        $overlay = $this->draw(0);

        $this->shouldWriteLong($overlay + 0x14, 1);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(10.0, 0.0, -1.1, $this->addressOf('_var_8c1d8d8c'), 12);
    }

    public function test_off(): void
    {
        $overlay = $this->draw(25);

        $this->shouldWriteLong($overlay + 0x14, 26);
    }

    public function test_wraps(): void
    {
        $overlay = $this->draw(30);

        $this->shouldWriteLong($overlay + 0x14, 31);
        $this->shouldWriteLong($overlay + 0x14, 0);
    }
};
