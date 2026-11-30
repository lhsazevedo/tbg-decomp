<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function shouldCopy(): void
    {
        $this->shouldCall('__quick_evn_mvn')->do(function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        });
    }

    private function draws(int $course, int $count, int $name, int $mark): void
    {
        $this->setSize('_SpriteDraw_8c014f54', 4);
        $this->setSize('__quick_evn_mvn', 4);
        $this->initUint32($this->addressOf('_var_courseVariants_8c1d9138') + 4, $course);
        $map = $this->alloc(0x24);

        $this->call('_drawStopMapCleared_8c02a984')->with($map);

        for ($i = 0; $i < 6; $i++) {
            $this->shouldCopy();
        }
        for ($i = 0; $i < $count; $i++) {
            $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.0, $map, $name + $i);
            $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.0, $map, $mark + $i);
            if ($i < $count - 1) {
                $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.5, $map, 1 + $i);
            }
        }
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $map, 0);
    }

    public function test_shinjukus_23_stops(): void
    {
        $this->draws(1, 23, 47, 24);
    }

    public function test_wangans_16_stops(): void
    {
        $this->draws(2, 16, 33, 17);
    }
};
