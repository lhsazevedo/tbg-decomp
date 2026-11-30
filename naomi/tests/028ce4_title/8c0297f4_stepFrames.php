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

    public function test_left_far(): void
    {
        $this->call('_stepFrames_8c0297f4')->with(100, 116, 0);
        $this->shouldReturn(8);
    }

    public function test_left_near(): void
    {
        $this->call('_stepFrames_8c0297f4')->with(100, 115, 0);
        $this->shouldReturn(16);
    }

    public function test_right_far(): void
    {
        $this->call('_stepFrames_8c0297f4')->with(100, 84, 1);
        $this->shouldReturn(8);
    }

    public function test_right_near(): void
    {
        $this->call('_stepFrames_8c0297f4')->with(100, 85, 1);
        $this->shouldReturn(16);
    }
};
