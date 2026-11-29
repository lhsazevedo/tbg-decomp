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

    public function test_draws_the_entry_with_its_uv_set(): void
    {
        $this->setSize('_njDrawQuadTexture', 4);
        $sheet = $this->sheet();

        $this->call('_QuadSpriteDraw_8c027660')->with($sheet, 1, 1, 10.0, 20.0, 0.5);

        // x1, y1, x2, y2, u1, v1, u2, v2
        $this->shouldDrawQuad([10.0, 20.0, 74.0, 52.0, 0.5, 0.25, 0.75, 0.625], 0.5);
    }
};
