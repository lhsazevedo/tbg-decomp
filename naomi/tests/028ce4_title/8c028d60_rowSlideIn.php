<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function initFloat(int $address, float $value): void
    {
        $this->initUint32($address, unpack('L', pack('f', $value))[1]);
    }

    private function screen(float $slide, float $x): int
    {
        $this->setSize('_njCos', 4);
        $screen = $this->alloc(0x84);
        $this->initFloat($screen + 0x48, 2.0);
        $this->initFloat($screen + 0x4c, $slide);
        $this->initFloat($screen + 0x54, $x);
        $this->initFloat($screen + 0x60, $x);
        return $screen;
    }

    public function test_row_0_advances_the_clock_and_slides(): void
    {
        $screen = $this->screen(43.9, 100.0);

        $this->call('_rowSlideIn_8c028d60')->with($screen, 0);

        $this->shouldWriteFloat($screen + 0x4c, 45.0);
        $this->shouldCall('_njCos')->with(0x2000)->andReturn(0.5);
        $this->shouldWriteFloat($screen + 0x54, 99.0);
        $this->shouldReturn(1);
    }

    public function test_clamps_to_80_degrees_and_stops_at_0(): void
    {
        $screen = $this->screen(150.0, 1.0);

        $this->call('_rowSlideIn_8c028d60')->with($screen, 3);

        $this->shouldCall('_njCos')->with(0x38e3)->andReturn(1.0);
        $this->shouldWriteFloat($screen + 0x60, -1.0);
        $this->shouldWriteFloat($screen + 0x60, 0.0);
        $this->shouldReturn(1);
    }

    public function test_rows_not_started_are_hidden(): void
    {
        $screen = $this->screen(20.0, 1.0);

        $this->call('_rowSlideIn_8c028d60')->with($screen, 3);

        $this->shouldReturn(0);
    }
};
