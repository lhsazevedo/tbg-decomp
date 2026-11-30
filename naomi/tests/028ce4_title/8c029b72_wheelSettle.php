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

    private function wheel(int $dir, int $first): int
    {
        $wheel = $this->alloc(0x20);
        $this->initUint32($wheel + 0x04, $dir);
        $this->initUint32($wheel + 0x08, $first);
        $this->initUint32($wheel + 0x0c, 7);
        return $wheel;
    }

    public function test_left_finishes_the_letter(): void
    {
        $wheel = $this->wheel(0, 3);

        $this->call('_wheelSettle_8c029b72')->with($wheel, 0x1234, 0x40);

        $this->shouldCall('_wheelStart_8c029818')->with($wheel, 2, 2.0);
        $this->shouldWriteLong($wheel + 0x0c, 7);
        $this->shouldCall('_wheelScrollLeft_8c029966')->with($wheel, 0x1234, 0x40);
        $this->shouldWriteLong($wheel + 0x00, 2);
    }

    public function test_right_finishes_the_letter(): void
    {
        $wheel = $this->wheel(1, 3);

        $this->call('_wheelSettle_8c029b72')->with($wheel, 0x1234, 0x40);

        $this->shouldCall('_wheelStart_8c029818')->with($wheel, 2, 2.0);
        $this->shouldWriteLong($wheel + 0x0c, 7);
        $this->shouldCall('_wheelScrollRight_8c0299de')->with($wheel, 0x1234, 0x40);
        $this->shouldWriteLong($wheel + 0x00, 2);
    }

    public function test_letter_26_idles(): void
    {
        $wheel = $this->wheel(1, 26);

        $this->call('_wheelSettle_8c029b72')->with($wheel, 0x1234, 0x40);

        $this->shouldWriteLong($wheel + 0x00, 3);
        $this->shouldCall('_wheelIdle_8c029a56')->with($wheel, 0x1234, 0x40);
    }

    public function test_other_directions_do_nothing(): void
    {
        $wheel = $this->wheel(2, 3);

        $this->call('_wheelSettle_8c029b72')->with($wheel, 0x1234, 0x40);
    }
};
