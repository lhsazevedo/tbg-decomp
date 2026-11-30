<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_draws_the_screen(): void
    {
        $this->setSize('__quick_evn_mvn', 4);
        $this->setSize('_QuadSpriteDraw_8c027660', 4);
        $sheet = 0x00c0ffe0;
        $select = $this->alloc(0x7c);
        $this->initUint32($select + 0x00, $sheet);
        $this->initUint32($select + 0x14, 3);

        $this->call('_drawCourseSelect_8c02af8c')->with($select);

        for ($i = 0; $i < 3; $i++) {
            $this->shouldCall('__quick_evn_mvn')->do(function () {
                $src = $this->registers[2]->value;
                $dst = $this->registers[1]->value;
                for ($i = 0; $i < $this->registers[0]->value; $i++) {
                    $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
                }
            });
        }
        $draws = [
            [0, 0, 0.0, 0.0, 0.1],
            [2, 0, 160.0, 376.0, 0.2],
            [4, 0, 56.0, 0.0, 0.2],
            [4, 1, 496.0, 0.0, 0.2],
            [1, 0, 64.0, 232.0, 0.2],
            [1, 1, 120.0, 88.0, 0.2],
            [1, 2, 328.0, 88.0, 0.2],
            [1, 3, 384.0, 232.0, 0.2],
            [5, 0, 48.0, 144.0, 0.2],
            [5, 1, 544.0, 144.0, 0.2],
            [6, 3, 176.0, 384.0, 0.2],
        ];
        foreach ($draws as [$sprite, $uv, $x, $y, $z]) {
            $this->shouldCall('_QuadSpriteDraw_8c027660')->with($sheet, $sprite, $uv, $x, $y, $z);
        }
    }
};
