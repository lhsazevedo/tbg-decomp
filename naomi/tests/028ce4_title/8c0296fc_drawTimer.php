<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $sheet = 0x00c0ffe0;

    private function initFloat(int $address, float $value): void
    {
        $this->initUint32($address, unpack("L", pack("f", $value))[1]);
    }

    private function useSheet(): void
    {
        $this->setSize('__quick_evn_mvn', 4);
        $this->initUint32($this->addressOf("_var_rankingSheet_8c1d912c") + 8, $this->sheet);
    }

    private function shouldCopy(string $fn): void
    {
        $this->shouldCall($fn)->do(function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        });
    }

    private function entry(int $timer): int
    {
        foreach (['_njSetQuadTexture', '_QuadSpriteDraw_8c027660', '__divls', '__modls'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->useSheet();
        $entry = $this->alloc(0xc0);
        $this->initUint32($entry + 0x0c, 0xff);
        $this->initUint32($entry + 0x64, $timer);
        return $entry;
    }

    private function shouldSplit(int $timer, int $seconds): void
    {
        $this->shouldCall('__divls')->with($timer, 30)->using(new RiroCallingConvention())->andReturn($seconds);
        $this->shouldCall('__modls')->with($seconds, 10)->using(new RiroCallingConvention())->andReturn($seconds % 10);
        $this->shouldCall('__divls')->with($timer, 30)->using(new RiroCallingConvention())->andReturn($seconds);
        $this->shouldCall('__divls')->with($seconds, 10)->using(new RiroCallingConvention())->andReturn(intdiv($seconds, 10));
    }

    public function test_two_digits(): void
    {
        $entry = $this->entry(601);

        $this->call('_drawTimer_8c0296fc')->with($entry);

        $this->shouldCopy('__quick_evn_mvn');
        $this->shouldWriteLong($entry + 0x64, 600);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0xffffffff);
        $this->shouldSplit(600, 20);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 0, 0, 544.0, 320.0, 0.2);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 0, 2, 496.0, 320.0, 0.2);
    }

    public function test_under_10_seconds_one_digit_on_the_left(): void
    {
        $entry = $this->entry(0);

        $this->call('_drawTimer_8c0296fc')->with($entry);

        $this->shouldCopy('__quick_evn_mvn');
        $this->shouldWriteLong($entry + 0x64, -1);
        $this->shouldWriteLong($entry + 0x64, 0);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0xffffffff);
        $this->shouldSplit(0, 0);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 0, 0, 496.0, 320.0, 0.2);
    }
};
