<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function initFloat(int $address, float $value): void
    {
        $this->initUint32($address, unpack('L', pack('f', $value))[1]);
    }

    /* Two entries; the second's offset is not a multiple of 4. */
    private function sheet(): int
    {
        $sheet = $this->alloc(0x60);
        $this->initUint32($sheet + 0x00, 0x08);
        $this->initUint32($sheet + 0x04, 0x13);
        $this->initUint32($sheet + 0x10, 0);
        $this->initUint16($sheet + 0x14, 64);
        $this->initUint16($sheet + 0x16, 32);
        foreach ([0.0, 0.0, 0.5, 0.25, 0.5, 0.25, 0.75, 0.625] as $i => $f) {
            $this->initFloat($sheet + 0x18 + $i * 4, $f);
        }
        return $sheet;
    }

    private function shouldDrawQuad(array $quad, float $z): void
    {
        $this->shouldCall('_njDrawQuadTexture')->do(function () use ($quad, $z) {
            $q = $this->registers[4]->value;
            foreach ($quad as $i => $value) {
                $bits = $this->memory->readUInt32($q + $i * 4)->value;
                $actual = unpack('f', pack('L', $bits))[1];
                if ($actual !== $value) {
                    throw new \Exception("quad word $i: expected $value, got $actual");
                }
            }
            if ($this->getFloatRegister(4) !== $z) {
                throw new \Exception("z: expected $z, got " . $this->getFloatRegister(4));
            }
        });
    }

    private function sprite(int $sheet, int $entry, int $uv, float $padX, float $padY): int
    {
        $sprite = $this->alloc(0x20);
        $this->initUint32($sprite + 0x00, $sheet);
        $this->initUint32($sprite + 0x04, $entry);
        $this->initUint32($sprite + 0x08, $uv);
        $this->initFloat($sprite + 0x0c, 10.0);
        $this->initFloat($sprite + 0x10, 20.0);
        $this->initFloat($sprite + 0x14, 0.5);
        $this->initFloat($sprite + 0x18, $padX);
        $this->initFloat($sprite + 0x1c, $padY);
        return $sprite;
    }

    public function test_grows_the_quad_by_the_padding(): void
    {
        $this->setSize('_njDrawQuadTexture', 4);
        $sprite = $this->sprite($this->sheet(), 1, 1, 4.0, 2.0);

        $this->call('_QuadSpriteDrawPadded_8c0275ac')->with($sprite);

        // x1, y1, x2, y2, u1, v1, u2, v2
        $this->shouldDrawQuad([6.0, 18.0, 78.0, 54.0, 0.5, 0.25, 0.75, 0.625], 0.5);
    }

    public function test_negative_padding_shrinks_it(): void
    {
        $this->setSize('_njDrawQuadTexture', 4);
        $sprite = $this->sprite($this->sheet(), 1, 0, -10.0, -10.0);

        $this->call('_QuadSpriteDrawPadded_8c0275ac')->with($sprite);

        $this->shouldDrawQuad([20.0, 30.0, 64.0, 42.0, 0.0, 0.0, 0.5, 0.25], 0.5);
    }
};
