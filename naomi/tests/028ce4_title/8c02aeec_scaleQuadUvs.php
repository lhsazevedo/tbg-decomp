<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function initFloat(int $address, float $value): void
    {
        $this->initUint32($address, unpack("L", pack("f", $value))[1]);
    }

    public function test_divides_each_quads_uvs(): void
    {
        $quads = $this->alloc(0x40);
        for ($i = 0; $i < 8; $i++) {
            $this->initFloat($quads + 0x10 + ($i >> 2) * 0x20 + ($i & 3) * 4, 32.0 * ($i + 1));
        }

        $this->call('_scaleQuadUvs_8c02aeec')->with($quads, 2, 256.0);

        for ($i = 0; $i < 8; $i++) {
            $this->shouldWriteFloat($quads + 0x10 + ($i >> 2) * 0x20 + ($i & 3) * 4, 0.125 * ($i + 1));
        }
    }

    public function test_none(): void
    {
        $this->call('_scaleQuadUvs_8c02aeec')->with(0, 0, 256.0);
    }
};
