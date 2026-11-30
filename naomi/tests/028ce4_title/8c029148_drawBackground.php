<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $sheet = 0x00c0ffe0;

    private function initFloat(int $address, float $value): void
    {
        $this->initUint32($address, unpack('L', pack('f', $value))[1]);
    }

    private function screen(int $mode): int
    {
        $this->setSize('_njSetQuadTexture', 4);
        $this->setSize('_QuadSpriteDraw_8c027660', 4);
        $this->initUint32($this->addressOf('_var_rankingSheet_8c1d912c') + 8, $this->sheet);
        $screen = $this->alloc(0x84);
        $this->initUint32($screen + 0x00, $mode);
        $this->initUint32($screen + 0x04, 0x40);
        $this->initFloat($screen + 0x2c, 10.0);
        $this->initFloat($screen + 0x30, 20.0);
        return $screen;
    }

    private function shouldDraw(float $x, float $y): void
    {
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 8, 0, $x, $y, 0.3);
    }

    public function test_fading_in_fills_the_top_left_tile(): void
    {
        $screen = $this->screen(0);

        $this->call('_drawBackground_8c029148')->with($screen);

        $this->shouldCall('_njSetQuadTexture')->with(1, 0x40ffffff);
        $this->shouldDraw(20.0, 10.0);
        $this->shouldDraw(0.0, 0.0);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0x40ffffff);
    }

    public function test_later_tiles_around_the_scroll(): void
    {
        $screen = $this->screen(1);

        $this->call('_drawBackground_8c029148')->with($screen);

        $this->shouldCall('_njSetQuadTexture')->with(1, 0x40ffffff);
        $this->shouldDraw(20.0, 10.0);
        $this->shouldDraw(-396.0, -374.0);
        $this->shouldDraw(180.0, -374.0);
        $this->shouldDraw(-556.0, 10.0);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0x40ffffff);
    }
};
