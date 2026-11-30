<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $sheet = 0x00c0ffe0;
    private int $texlist = 0x00c0ffd0;
    // measured
    private int $shade = 0xffff58;

    private function select(int $course, int $dir, int $frame): int
    {
        $this->setSize('__quick_evn_mvn', 4);
        $this->setSize('_SpriteGetQuadSize_8c027570', 4);
        $this->setSize('_njDrawPolygon', 4);
        $select = $this->alloc(0x7c);
        $this->initUint32($select + 0x00, $this->sheet);
        $this->initUint32($select + 0x04, $this->texlist);
        $this->initUint32($select + 0x14, $course);
        $this->initUint32($select + 0x18, 7);
        $this->initUint32($select + 0x1c, $dir);
        $this->initUint32($select + 0x20, $frame);
        return $select;
    }

    private function shouldCopyTables(): void
    {
        for ($i = 0; $i < 3; $i++) {
            $this->shouldCall('__quick_evn_mvn')->do(function () {
                $src = $this->registers[2]->value;
                $dst = $this->registers[1]->value;
                for ($i = 0; $i < $this->registers[0]->value; $i++) {
                    $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
                }
            });
        }
    }

    private function shouldDrawPanels(): void
    {
        foreach ([[64.0, 232.0], [120.0, 88.0], [328.0, 88.0], [384.0, 232.0]] as [$x, $y]) {
            $this->shouldCall('_SpriteGetQuadSize_8c027570')->with($this->sheet, 1);
            $shade = $this->shade;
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

    public function test_moving_to_the_next(): void
    {
        $select = $this->select(1, 0, 5);

        $this->call('_moveCursor_8c02b0e8')->with($select);

        $this->shouldCopyTables();
        $this->shouldWriteLong($select + 0x20, 6);
        $this->shouldDrawPanels();
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with(
            $this->sheet, 8, 0, 120.0 + 17.333334 * 6, 88.0, 1.0
        );
        $this->shouldCall('_njQuadTextureEnd');
    }

    public function test_moving_to_the_previous(): void
    {
        $select = $this->select(2, 1, 4);

        $this->call('_moveCursor_8c02b0e8')->with($select);

        $this->shouldCopyTables();
        $this->shouldWriteLong($select + 0x20, 5);
        $this->shouldDrawPanels();
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with(
            $this->sheet, 8, 0, 328.0 - 17.333334 * 5, 88.0, 1.0
        );
        $this->shouldCall('_njQuadTextureEnd');
    }

    public function test_arriving_back(): void
    {
        $select = $this->select(3, 1, 11);

        $this->call('_moveCursor_8c02b0e8')->with($select);

        $this->shouldCopyTables();
        $this->shouldWriteLong($select + 0x20, 12);
        $this->shouldWriteLong($select + 0x14, 2);
        $this->shouldWriteLong($select + 0x18, 0);
        $this->shouldWriteLong($select + 0x20, 0);
        $this->shouldWriteLong($select + 0x24, 3);
        $this->shouldDrawPanels();
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 8, 0, 328.0, 88.0, 1.0);
        $this->shouldCall('_njQuadTextureEnd');
    }

    public function test_arriving_next(): void
    {
        $select = $this->select(0, 0, 11);

        $this->call('_moveCursor_8c02b0e8')->with($select);

        $this->shouldCopyTables();
        $this->shouldWriteLong($select + 0x20, 12);
        $this->shouldWriteLong($select + 0x14, 1);
        $this->shouldWriteLong($select + 0x18, 0);
        $this->shouldWriteLong($select + 0x20, 0);
        $this->shouldWriteLong($select + 0x24, 3);
        $this->shouldDrawPanels();
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 8, 0, 120.0, 88.0, 1.0);
        $this->shouldCall('_njQuadTextureEnd');
    }

    public function test_neither_direction(): void
    {
        $select = $this->select(0, 2, 0);

        $this->call('_moveCursor_8c02b0e8')->with($select);

        $this->shouldCopyTables();
        $this->shouldWriteLong($select + 0x20, 1);
        $this->shouldDrawPanels();
        $this->shouldCall('_njQuadTextureEnd');
    }
};
