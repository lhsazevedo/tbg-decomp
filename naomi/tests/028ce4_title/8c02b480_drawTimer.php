<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $sheet = 0x00c0ffe0;

    private function select(int $timer): int
    {
        foreach (['__quick_evn_mvn', '_QuadSpriteDraw_8c027660', '__divls', '__modls'] as $fn) {
            $this->setSize($fn, 4);
        }
        $select = $this->alloc(0x7c);
        $this->initUint32($select + 0x00, $this->sheet);
        $this->initUint32($select + 0x10, $timer);
        return $select;
    }

    private function shouldCopyPositions(): void
    {
        $this->shouldCall('__quick_evn_mvn')->do(function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        });
    }

    private function shouldSplit(int $timer, int $seconds): void
    {
        $this->shouldCall('__divls')->with($timer, 30)->using(new RiroCallingConvention())->andReturn($seconds);
        $this->shouldCall('__divls')->with($seconds, 10)->using(new RiroCallingConvention())->andReturn(intdiv($seconds, 10));
        $this->shouldCall('__divls')->with($timer, 30)->using(new RiroCallingConvention())->andReturn($seconds);
        $this->shouldCall('__modls')->with($seconds, 10)->using(new RiroCallingConvention())->andReturn($seconds % 10);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 7, intdiv($seconds, 10), 272.0, 264.0, 0.2);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 7, $seconds % 10, 320.0, 264.0, 0.2);
    }

    public function test_counts_down(): void
    {
        $select = $this->select(480);

        $this->call('_drawTimer_8c02b480')->with($select);

        $this->shouldCopyPositions();
        $this->shouldWriteLong($select + 0x10, 479);
        $this->shouldSplit(479, 15);
    }

    public function test_stops_at_zero(): void
    {
        $select = $this->select(0);

        $this->call('_drawTimer_8c02b480')->with($select);

        $this->shouldCopyPositions();
        $this->shouldWriteLong($select + 0x10, -1);
        $this->shouldWriteLong($select + 0x10, 0);
        $this->shouldSplit(0, 0);
    }
};
