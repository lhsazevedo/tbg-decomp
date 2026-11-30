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

    public function test_stops(): void
    {
        $wheel = $this->alloc(0x20);

        $this->call('_wheelStop_8c0297da')->with($wheel);

        $this->shouldWriteLong($wheel + 0x00, 3);
        $this->shouldWriteLong($wheel + 0x0c, 0);
        $this->shouldWriteLong($wheel + 0x10, 0);
        $this->shouldWriteFloat($wheel + 0x18, 0.0);
        $this->shouldWriteFloat($wheel + 0x1c, 0.0);
        $this->shouldWriteFloat($wheel + 0x14, 0.0);
    }
};
