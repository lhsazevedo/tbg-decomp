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
        $this->setSize('__quick_odd_mvn', 4);
        $this->setSize('__slow_mvn', 4);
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

    public function test_draws_the_frame(): void
    {
        $this->setSize('_njSetQuadTexture', 4);
        $this->setSize('_QuadSpriteDraw_8c027660', 4);
        $this->useSheet();
        $entry = $this->alloc(0xc0);
        $this->initUint32($entry + 0x0c, 0x10);

        $this->call('_drawFrame_8c029c1a')->with($entry);

        $this->shouldCopy('__quick_odd_mvn');
        $this->shouldCopy('__slow_mvn');
        $this->shouldCall('_njSetQuadTexture')->with(0, 0x10ffffff);
        foreach ([[6, 120.0, 16.0], [1, 64.0, 320.0], [7, 0.0, 96.0]] as [$sprite, $x, $y]) {
            $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, $sprite, 0, $x, $y, 0.1);
        }
    }
};
