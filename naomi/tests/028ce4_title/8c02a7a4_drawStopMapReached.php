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

    private function map(int $course, int $blink): int
    {
        $this->setSize('_SpriteDraw_8c014f54', 4);
        $this->setSize('__quick_evn_mvn', 4);
        $this->initUint32($this->addressOf('_var_courseVariants_8c1d9138') + 4, $course);
        $map = $this->alloc(0x24);
        $this->initUint32($map + 0x14, $blink);
        return $map;
    }

    private function shouldCopyAll(): void
    {
        for ($i = 0; $i < 5; $i++) {
            $this->shouldCopy();
        }
    }

    private function shouldDrawStop(int $map, int $name, int $mark): void
    {
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.0, $map, $name);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.0, $map, $mark);
    }

    public function test_draws_the_stops_reached_and_the_next(): void
    {
        $map = $this->map(0, 3);

        $this->call('_drawStopMapReached_8c02a7a4')->with($map, 1);

        $this->shouldCopyAll();
        $this->shouldDrawStop($map, 47, 24);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.5, $map, 1);
        $this->shouldDrawStop($map, 48, 25);
        $this->shouldWriteLong($map + 0x14, 4);
        $this->shouldDrawStop($map, 49, 26);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.5, $map, 2);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $map, 0);
    }

    public function test_hides_the_next(): void
    {
        $map = $this->map(3, 20);

        $this->call('_drawStopMapReached_8c02a7a4')->with($map, 0);

        $this->shouldCopyAll();
        $this->shouldDrawStop($map, 33, 17);
        $this->shouldWriteLong($map + 0x14, 21);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $map, 0);
    }

    public function test_none_reached_restarts_the_blink(): void
    {
        $map = $this->map(2, 36);

        $this->call('_drawStopMapReached_8c02a7a4')->with($map, -1);

        $this->shouldCopyAll();
        $this->shouldWriteLong($map + 0x14, 37);
        $this->shouldWriteLong($map + 0x14, 0);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $map, 0);
    }
};
