<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $sheet = 0x00c0ffe0;

    private function initFloat(int $address, float $value): void
    {
        $this->initUint32($address, unpack('L', pack('f', $value))[1]);
    }

    private function screen(int $mode, int $table, int $highlight, int $blink): int
    {
        $this->setSize('_CabinetGetRanking_8c0249d0', 4);
        $this->setSize('_QuadSpriteDraw_8c027660', 4);
        $this->setSize('__quick_evn_mvn', 4);
        $this->setSize('__modls', 4);
        $this->setSize('__divls', 4);
        $this->initUint32($this->addressOf('_var_rankingSheet_8c1d912c') + 8, $this->sheet);
        $screen = $this->alloc(0x84);
        $this->initUint32($screen + 0x00, $mode);
        $this->initUint32($screen + 0x0c, $table);
        $this->initUint32($screen + 0x10, $highlight);
        $this->initUint32($screen + 0x40, $blink);
        $this->initFloat($screen + 0x54, 10.7);
        $this->initFloat($screen + 0x58, 20.0);
        return $screen;
    }

    private function entries(int $rank, array $name, int $stage, int $score): int
    {
        // two entries alike
        $entries = $this->alloc(0x20);
        foreach ([0, 0x10] as $entry) {
            $this->initUint8($entries + $entry, $rank);
            foreach ($name as $i => $letter) {
                $this->initUint8($entries + $entry + 1 + $i, $letter & 0xff);
            }
            $this->initUint8($entries + $entry + 4, $stage);
            $this->initUint32($entries + $entry + 8, $score);
        }
        return $entries;
    }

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

    private function shouldDraw(int $sprite, int $uv, float $x, float $y): void
    {
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, $sprite, $uv, $x, $y, 0.4);
    }

    public function test_highlighted_row_blinks_and_hidden_row_ends(): void
    {
        $screen = $this->screen(2, 1, 0, 0);
        $entries = $this->entries(3, [0, 1, -1], 2, 7);

        $this->call('_drawRows_8c028e04')->with($screen);

        $this->shouldCopy();
        $this->shouldCall('_CabinetGetRanking_8c0249d0')->with(1)->andReturn($entries);
        $this->shouldCall('_rowShown_8c028e00')->with($screen, 0)->andReturn(1);
        $this->shouldWriteLong($screen + 0x40, 1);
        $this->shouldDraw(15, 0, 32.0, 112.0);
        $this->shouldDraw(15, 0, 576.0, 112.0);
        $this->shouldDraw(11, 3, 98.0, 112.0);
        $this->shouldDraw(12, 0, 146.0, 112.0);
        $this->shouldDraw(12, 1, 170.0, 112.0);
        // table 1's stage sprite
        $this->shouldDraw(4, 2, 256.0, 112.0);
        $this->shouldDraw(13, 0, 506.0, 120.0);
        $this->shouldCall('__modls')->with(7, 10)->using(new RiroCallingConvention())->andReturn(7);
        $this->shouldDraw(17, 7, 570.0, 120.0);
        $this->shouldCall('_rowShown_8c028e00')->with($screen, 1)->andReturn(0);
    }

    public function test_tenth_place_and_three_digit_score(): void
    {
        $screen = $this->screen(1, 0, 5, 0);
        $entries = $this->entries(10, [2, 3, 4], 6, 123);

        $this->call('_drawRows_8c028e04')->with($screen);

        $this->shouldCopy();
        $this->shouldCall('_CabinetGetRanking_8c0249d0')->with(0)->andReturn($entries);
        $this->shouldCall('_rowSlideIn_8c028d60')->with($screen, 0)->andReturn(1);
        $this->shouldDraw(11, 0, 98.0, 112.0);
        $this->shouldDraw(11, 1, 74.0, 112.0);
        $this->shouldDraw(12, 2, 146.0, 112.0);
        $this->shouldDraw(12, 3, 170.0, 112.0);
        $this->shouldDraw(12, 4, 194.0, 112.0);
        // table 0's stage sprite
        $this->shouldDraw(9, 6, 256.0, 112.0);
        $this->shouldDraw(13, 0, 506.0, 120.0);
        $this->shouldCall('__modls')->with(123, 10)->using(new RiroCallingConvention())->andReturn(3);
        $this->shouldDraw(17, 3, 570.0, 120.0);
        $this->shouldCall('__modls')->with(123, 100)->using(new RiroCallingConvention())->andReturn(23);
        $this->shouldCall('__divls')->with(23, 10)->using(new RiroCallingConvention())->andReturn(2);
        $this->shouldDraw(17, 2, 554.0, 120.0);
        $this->shouldCall('__divls')->with(123, 100)->using(new RiroCallingConvention())->andReturn(1);
        $this->shouldDraw(17, 1, 538.0, 120.0);
        $this->shouldCall('_rowSlideIn_8c028d60')->with($screen, 1)->andReturn(0);
    }

    public function test_blink_wraps_after_16_frames(): void
    {
        $screen = $this->screen(2, 1, 0, 15);
        $entries = $this->entries(1, [-1, -1, -1], 0, 0);

        $this->call('_drawRows_8c028e04')->with($screen);

        $this->shouldCopy();
        $this->shouldCall('_CabinetGetRanking_8c0249d0')->with(1)->andReturn($entries);
        $this->shouldCall('_rowShown_8c028e00')->with($screen, 0)->andReturn(1);
        $this->shouldWriteLong($screen + 0x40, 16);
        $this->shouldWriteLong($screen + 0x40, 0);
        $this->shouldDraw(11, 1, 98.0, 112.0);
        $this->shouldDraw(4, 0, 256.0, 112.0);
        $this->shouldDraw(13, 0, 506.0, 120.0);
        $this->shouldCall('__modls')->with(0, 10)->using(new RiroCallingConvention())->andReturn(0);
        $this->shouldDraw(17, 0, 570.0, 120.0);
        // the second row is 32 lower and at its own x
        $this->shouldCall('_rowShown_8c028e00')->with($screen, 1)->andReturn(1);
        $this->shouldDraw(11, 1, 108.0, 144.0);
        $this->shouldDraw(4, 0, 266.0, 144.0);
        $this->shouldDraw(13, 0, 516.0, 152.0);
        $this->shouldCall('__modls')->with(0, 10)->using(new RiroCallingConvention())->andReturn(0);
        $this->shouldDraw(17, 0, 580.0, 152.0);
        $this->shouldCall('_rowShown_8c028e00')->with($screen, 2)->andReturn(0);
    }
};
