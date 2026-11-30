<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function initFloat(int $address, float $value): void
    {
        $this->initUint32($address, unpack('L', pack('f', $value))[1]);
    }

    public function test_scrolls(): void
    {
        $screen = $this->alloc(0x84);
        $this->initFloat($screen + 0x2c, 10.0);
        $this->initFloat($screen + 0x30, 92.0);

        $this->call('_scrollBackground_8c029080')->with($screen);

        $this->shouldWriteFloat($screen + 0x2c, 11.0);
        $this->shouldWriteFloat($screen + 0x30, 95.0);
    }

    public function test_wraps(): void
    {
        $screen = $this->alloc(0x84);
        $this->initFloat($screen + 0x2c, 288.0);
        $this->initFloat($screen + 0x30, 93.0);

        $this->call('_scrollBackground_8c029080')->with($screen);

        $this->shouldWriteFloat($screen + 0x2c, 289.0);
        $this->shouldWriteFloat($screen + 0x2c, 0.0);
        $this->shouldWriteFloat($screen + 0x30, 96.0);
        $this->shouldWriteFloat($screen + 0x30, 0.0);
    }
};
