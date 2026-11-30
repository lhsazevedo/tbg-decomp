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

    public function test_slides_the_letters(): void
    {
        $this->setSize('_njSetQuadTextureColor', 4);
        $this->setSize('_QuadSpriteDrawPadded_8c0275ac', 4);
        $wheel = $this->alloc(0x20);
        $this->initUint32($wheel + 0x0c, 2);
        $this->initFloat($wheel + 0x18, 13.0);
        $this->initFloat($wheel + 0x1c, 10.0);
        $thresholds = $this->alloc(4);
        // sp+4 in both objects
        $sprite = 0xffffc8;

        $this->call('_wheelScrollRight_8c0299de')->with($wheel, $thresholds, 0x40);

        $this->shouldCall('_njSetQuadTextureColor')->with(0x80808080);
        for ($i = 0; $i < 9; $i++) {
            $this->shouldCall('_setupLetter_8c029920')->with($sprite, $wheel, $i)->do(function () use ($sprite) {
                $this->memory->writeUInt32($sprite + 0x0c, U32::of(unpack('L', pack('f', 100.0))[1]));
            });
            $this->shouldWriteFloat($sprite + 0x0c, 100.0 + 1 * (in_array($i, [4, 5]) ? 26.0 : 20.0));
            $this->shouldCall('_QuadSpriteDrawPadded_8c0275ac')->with($sprite);
        }
        $this->shouldCall('_wheelStep_8c029868')->with($wheel, $thresholds, 1);
    }
};
