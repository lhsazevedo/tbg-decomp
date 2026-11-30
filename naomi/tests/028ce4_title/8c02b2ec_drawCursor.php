<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $sheet = 0x00c0ffe0;
    private int $texlist = 0x00c0ffd0;

    protected function isAsmObject(): bool
    {
        return str_contains($this->objectFile, '/asm/');
    }

    private function select(int $course, int $blink): int
    {
        $this->setSize('__quick_evn_mvn', 4);
        $this->setSize('_njDrawPolygon', 4);
        $select = $this->alloc(0x7c);
        $this->initUint32($select + 0x00, $this->sheet);
        $this->initUint32($select + 0x04, $this->texlist);
        $this->initUint32($select + 0x14, $course);
        $this->initUint32($select + 0x18, 5);
        $this->initUint32($select + 0x28, $blink);
        return $select;
    }

    private function shouldShadeAllBut(int $course): void
    {
        for ($i = 0; $i < 2; $i++) {
            $this->shouldCall('__quick_evn_mvn')->do(function () {
                $src = $this->registers[2]->value;
                $dst = $this->registers[1]->value;
                for ($i = 0; $i < $this->registers[0]->value; $i++) {
                    $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
                }
            });
        }
        // measured; the two objects' frames differ by a word
        $shade = $this->isAsmObject() ? 0xffff90 : 0xffff94;
        foreach ([[64.0, 232.0], [120.0, 88.0], [328.0, 88.0], [384.0, 232.0]] as $i => [$x, $y]) {
            if ($i === $course) {
                continue;
            }
            $this->shouldCall('_njDrawPolygon')->with($shade, 4, 1)->do(function () use ($shade, $x, $y) {
                $expected = [
                    [$x, $y], [$x, $y + 128.0], [$x + 192.0, $y], [$x + 192.0, $y + 128.0],
                ];
                foreach ($expected as $k => [$vx, $vy]) {
                    $words = [
                        unpack("L", pack("f", $vx))[1], unpack("L", pack("f", $vy))[1],
                        unpack("L", pack("f", 1.0))[1], 0x80000000,
                    ];
                    foreach ($words as $w => $word) {
                        $got = $this->memory->readUInt32($shade + $k * 16 + $w * 4)->value;
                        if ($got !== $word) {
                            throw new \Exception(sprintf("shade[%d] word %d = %08x, expected %08x", $k, $w, $got, $word));
                        }
                    }
                }
            });
        }
        $this->shouldCall('_njSetTexture')->with($this->texlist);
        $this->shouldCall('_njQuadTextureStart')->with(1);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0xffffffff);
    }

    public function test_cursor_shown(): void
    {
        $select = $this->select(2, 1);

        $this->call('_drawCursor_8c02b2ec')->with($select);

        $this->shouldShadeAllBut(2);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 8, 5, 328.0, 88.0, 0.2);
        $this->shouldCall('_njQuadTextureEnd');
    }

    public function test_cursor_hidden(): void
    {
        $select = $this->select(0, 2);

        $this->call('_drawCursor_8c02b2ec')->with($select);

        $this->shouldShadeAllBut(0);
        $this->shouldWriteLong($select + 0x28, 0);
        $this->shouldCall('_njQuadTextureEnd');
    }
};
