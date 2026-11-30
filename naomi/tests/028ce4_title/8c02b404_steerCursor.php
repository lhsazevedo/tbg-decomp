<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function select(int $course, int $moving, int $cooldown): int
    {
        $this->setSize('_var_midiHandles_8c0fcd28', 0x20);
        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28'), 0xcafe0000);
        $select = $this->alloc(0x7c);
        $this->initUint32($select + 0x14, $course);
        $this->initUint32($select + 0x18, $moving);
        $this->initUint32($select + 0x1c, 7);
        $this->initUint32($select + 0x24, $cooldown);
        $this->initUint32($select + 0x2c, 120);
        $this->initUint32($select + 0x30, 136);
        return $select;
    }

    private function shouldMove(int $select, int $dir): void
    {
        $this->shouldCall('_sdMidiPlay')->with(0xcafe0000, 1, 22, 0);
        $this->shouldWriteLong($select + 0x18, 1);
        $this->shouldWriteLong($select + 0x1c, $dir);
    }

    public function test_cooling_down(): void
    {
        $select = $this->select(1, 0, 1);

        $this->call('_steerCursor_8c02b404')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(200);
        $this->shouldWriteLong($select + 0x24, 0);
    }

    public function test_right_moves_to_the_next(): void
    {
        $select = $this->select(2, 0, 0);

        $this->call('_steerCursor_8c02b404')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(137);
        $this->shouldWriteLong($select + 0x24, -1);
        $this->shouldMove($select, 0);
    }

    public function test_right_stops_at_the_last(): void
    {
        $select = $this->select(3, 0, 0);

        $this->call('_steerCursor_8c02b404')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(137);
        $this->shouldWriteLong($select + 0x24, -1);
    }

    public function test_right_while_moving(): void
    {
        $select = $this->select(0, 1, 0);

        $this->call('_steerCursor_8c02b404')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(137);
        $this->shouldWriteLong($select + 0x24, -1);
    }

    public function test_left_moves_to_the_previous(): void
    {
        $select = $this->select(1, 0, 0);

        $this->call('_steerCursor_8c02b404')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(119);
        $this->shouldWriteLong($select + 0x24, -1);
        $this->shouldMove($select, 1);
    }

    public function test_left_stops_at_the_first(): void
    {
        $select = $this->select(0, 0, 0);

        $this->call('_steerCursor_8c02b404')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(119);
        $this->shouldWriteLong($select + 0x24, -1);
    }

    public function test_left_while_moving(): void
    {
        $select = $this->select(2, 1, 0);

        $this->call('_steerCursor_8c02b404')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(119);
        $this->shouldWriteLong($select + 0x24, -1);
    }

    public function test_centred(): void
    {
        $select = $this->select(1, 0, 0);

        $this->call('_steerCursor_8c02b404')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(128);
        $this->shouldWriteLong($select + 0x24, -1);
    }
};
