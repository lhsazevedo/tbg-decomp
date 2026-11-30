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

    public function test_shows_the_prompt(): void
    {
        $map = $this->map(0, 19);

        $this->call('_drawStopMapStart_8c02a678')->with($map);

        $this->shouldCopy();
        $this->shouldCopy();
        $this->shouldCopy();
        $this->shouldWriteLong($map + 0x14, 20);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.0, $map, 47);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -4.0, $map, 24);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $map, 0);
    }

    public function test_hides_the_prompt(): void
    {
        $map = $this->map(2, 20);

        $this->call('_drawStopMapStart_8c02a678')->with($map);

        $this->shouldCopy();
        $this->shouldCopy();
        $this->shouldCopy();
        $this->shouldWriteLong($map + 0x14, 21);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $map, 0);
    }

    public function test_restarts_the_blink(): void
    {
        $map = $this->map(2, 36);

        $this->call('_drawStopMapStart_8c02a678')->with($map);

        $this->shouldCopy();
        $this->shouldCopy();
        $this->shouldCopy();
        $this->shouldWriteLong($map + 0x14, 37);
        $this->shouldWriteLong($map + 0x14, 0);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -5.0, $map, 0);
    }
};
