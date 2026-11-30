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

    private function wheel(int $first, int $counter): array
    {
        $this->setSize('_CabinetGetAxis_8c024c26', 4);
        $wheel = $this->alloc(0x20);
        $this->initUint32($wheel + 0x08, $first);
        $this->initUint32($wheel + 0x0c, $counter);
        $this->initUint32($wheel + 0x10, 4);
        $thresholds = $this->alloc(4);
        $this->initUint8($thresholds + 0, 100);
        $this->initUint8($thresholds + 1, 50);
        return [$wheel, $thresholds];
    }

    public function test_mid_step(): void
    {
        [$wheel, $thresholds] = $this->wheel(3, 2);

        $this->call('_wheelStep_8c029868')->with($wheel, $thresholds, 0);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(120);
        $this->shouldWriteLong($wheel + 0x0c, 3);
    }

    public function test_left_wraps_and_keeps_going(): void
    {
        [$wheel, $thresholds] = $this->wheel(30, 3);

        $this->call('_wheelStep_8c029868')->with($wheel, $thresholds, 0);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(120);
        $this->shouldWriteLong($wheel + 0x0c, 4);
        $this->shouldWriteLong($wheel + 0x08, 0);
        $this->shouldCall('_stepFrames_8c0297f4')->with(100, 120, 0)->andReturn(8);
        $this->shouldCall('_wheelStart_8c029818')->with($wheel, 0, 3.0);
    }

    public function test_left_stops(): void
    {
        [$wheel, $thresholds] = $this->wheel(5, 3);

        $this->call('_wheelStep_8c029868')->with($wheel, $thresholds, 0);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(100);
        $this->shouldWriteLong($wheel + 0x0c, 4);
        $this->shouldWriteLong($wheel + 0x08, 6);
        $this->shouldCall('_wheelStop_8c0297da')->with($wheel);
    }

    public function test_right_wraps_and_keeps_going(): void
    {
        [$wheel, $thresholds] = $this->wheel(0, 3);

        $this->call('_wheelStep_8c029868')->with($wheel, $thresholds, 1);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(20);
        $this->shouldWriteLong($wheel + 0x0c, 4);
        $this->shouldWriteLong($wheel + 0x08, -1);
        $this->shouldWriteLong($wheel + 0x08, 30);
        $this->shouldCall('_stepFrames_8c0297f4')->with(50, 20, 1)->andReturn(16);
        $this->shouldCall('_wheelStart_8c029818')->with($wheel, 1, 11.0);
    }

    public function test_right_stops(): void
    {
        [$wheel, $thresholds] = $this->wheel(5, 3);

        $this->call('_wheelStep_8c029868')->with($wheel, $thresholds, 1);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(50);
        $this->shouldWriteLong($wheel + 0x0c, 4);
        $this->shouldWriteLong($wheel + 0x08, 4);
        $this->shouldCall('_wheelStop_8c0297da')->with($wheel);
    }

    public function test_other_directions_do_nothing(): void
    {
        [$wheel, $thresholds] = $this->wheel(5, 3);

        $this->call('_wheelStep_8c029868')->with($wheel, $thresholds, 2);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(50);
        $this->shouldWriteLong($wheel + 0x0c, 4);
    }
};
