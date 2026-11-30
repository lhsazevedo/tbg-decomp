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

    public function test_wraps_the_letter(): void
    {
        $this->useSheet();
        $sprite = $this->alloc(0x20);
        $wheel = $this->alloc(0x20);
        $this->initUint32($wheel + 0x08, 28);

        $this->call('_setupLetter_8c029920')->with($sprite, $wheel, 5);

        $this->shouldWriteLong($sprite + 0x00, $this->sheet);
        $this->shouldWriteLong($sprite + 0x04, 3);
        $this->shouldWriteLong($sprite + 0x08, 2);
        $this->shouldWriteFloat($sprite + 0x0c, 384.0);
        $this->shouldWriteFloat($sprite + 0x10, 112.0);
        $this->shouldWriteFloat($sprite + 0x14, 0.2);
        $this->shouldWriteFloat($sprite + 0x18, -10.0);
        $this->shouldWriteFloat($sprite + 0x1c, -10.0);
    }

    public function test_plain_letter(): void
    {
        $this->useSheet();
        $sprite = $this->alloc(0x20);
        $wheel = $this->alloc(0x20);
        $this->initUint32($wheel + 0x08, 3);

        $this->call('_setupLetter_8c029920')->with($sprite, $wheel, 0);

        $this->shouldWriteLong($sprite + 0x00, $this->sheet);
        $this->shouldWriteLong($sprite + 0x04, 3);
        $this->shouldWriteLong($sprite + 0x08, 3);
        $this->shouldWriteFloat($sprite + 0x0c, -64.0);
        $this->shouldWriteFloat($sprite + 0x10, 112.0);
        $this->shouldWriteFloat($sprite + 0x14, 0.2);
        $this->shouldWriteFloat($sprite + 0x18, -10.0);
        $this->shouldWriteFloat($sprite + 0x1c, -10.0);
    }
};
