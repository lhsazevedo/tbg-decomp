<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_draws_both_halves(): void
    {
        $this->setSize('__quick_evn_mvn', 4);
        $this->setSize('_njDrawQuadTexture', 4);
        $select = $this->alloc(0x7c);
        // measured
        $quads = 0xffffa4;
        $expected = [
            152.0, 16.0, 324.0, 72.0, 0.0, 0.0, 172.0, 56.0,
            324.0, 16.0, 496.0, 72.0, 0.0, 56.0, 172.0, 112.0,
        ];

        $this->call('_drawHeader_8c02af1e')->with($select);

        $this->shouldCall('__quick_evn_mvn')->do(function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        });
        $this->shouldCall('_scaleQuadUvs_8c02aeec')->with($quads, 2, 256.0)->do(function () use ($quads, $expected) {
            foreach ($expected as $i => $value) {
                $got = unpack("f", pack("L", $this->memory->readUInt32($quads + $i * 4)->value))[1];
                if ($got !== $value) {
                    throw new \Exception("quads[$i] = $got, expected $value");
                }
            }
        });
        $this->shouldCall('_njSetTexture')->with($select + 0x70);
        $this->shouldCall('_njQuadTextureStart')->with(1);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0xffffffff);
        $this->shouldCall('_njDrawQuadTexture')->with($quads, 0.2);
        $this->shouldCall('_njDrawQuadTexture')->with($quads + 0x20, 0.2);
        $this->shouldCall('_njQuadTextureEnd');
    }
};
