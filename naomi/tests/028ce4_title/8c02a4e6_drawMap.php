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

    private function intro(int $course, int $mapY): int
    {
        $this->setSize('_SpriteDraw_8c014f54', 4);
        $this->setSize('__quick_evn_mvn', 4);
        $this->initUint32($this->addressOf('_var_courseVariants_8c1d9138') + 4, $course);
        $intro = $this->alloc(0x24);
        $this->initUint32($intro + 0x20, $mapY);
        return $intro;
    }

    public function test_slides_shinjukus_map(): void
    {
        $intro = $this->intro(0, 50);

        $this->call('_drawMap_8c02a4e6')->with($intro);

        $this->shouldCopy();
        $this->shouldWriteLong($intro + 0x20, 40);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(104.0, 104.0, -3.0, $intro, 23);
    }

    public function test_wangans_map_stops_in_place(): void
    {
        $intro = $this->intro(3, 5);

        $this->call('_drawMap_8c02a4e6')->with($intro);

        $this->shouldCopy();
        $this->shouldWriteLong($intro + 0x20, -5);
        $this->shouldWriteLong($intro + 0x20, 0);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(104.0, 144.0, -3.0, $intro, 16);
    }
};
