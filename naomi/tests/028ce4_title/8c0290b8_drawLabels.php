<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_draws_the_labels_in_the_screens_alpha(): void
    {
        $this->setSize('_njSetQuadTextureColor', 4);
        $this->setSize('_QuadSpriteDraw_8c027660', 4);
        $this->setSize('__quick_evn_mvn', 4);
        $sheet = 0x00c0ffe0;
        $this->initUint32($this->addressOf('_var_rankingSheet_8c1d912c') + 8, $sheet);
        $screen = $this->alloc(0x84);
        $this->initUint32($screen + 0x04, 0x80);
        $this->initUint32($screen + 0x0c, 1);
        $copy = function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        };

        $this->call('_drawLabels_8c0290b8')->with($screen);

        $this->shouldCall('__quick_evn_mvn')->do($copy);
        $this->shouldCall('__quick_evn_mvn')->do($copy);
        $this->shouldCall('_njSetQuadTextureColor')->with(0x80ffffff);
        $labels = [
            [16, 200.0, 8.0], [18, 80.0, 80.0], [19, 152.0, 80.0], [20, 306.0, 80.0],
            [21, 484.0, 80.0], [10, 471.0, 23.0], [2, 37.0, 107.0], [2, 37.0, 441.0],
        ];
        foreach ($labels as [$sprite, $x, $y]) {
            $this->shouldCall('_QuadSpriteDraw_8c027660')->with($sheet, $sprite, 0, $x, $y, 0.4);
        }
        // the table's name
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($sheet, 14, 1, 472.0, 24.0, 0.4);
    }
};
