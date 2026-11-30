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

    private function entry(int $alpha): int
    {
        foreach (['_njSetTexture', '_njQuadTextureStart', '_njSetQuadTexture', '_njQuadTextureEnd'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->initUint32($this->addressOf('_var_rankingSheet_8c1d912c'), 0x00c0ffe4);
        $entry = $this->alloc(0xc0);
        $this->initUint32($entry + 0x0c, $alpha);
        return $entry;
    }

    private function shouldDraw(int $entry): void
    {
        $this->shouldCall('_njSetTexture')->with(0x00c0ffe4);
        $this->shouldCall('_njQuadTextureStart')->with(1);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0xffffffff);
        $this->shouldCall('_drawFrame_8c029c1a')->with($entry);
        $this->shouldCall('_drawWheel_8c029c02')->with($entry);
        $this->shouldCall('_drawTimer_8c0296fc')->with($entry);
        $this->shouldCall('_drawName_8c0295f0')->with($entry);
        $this->shouldCall('_njQuadTextureEnd');
    }

    public function test_fades(): void
    {
        $entry = $this->entry(5);

        $this->call('_nameEntryFadeOut_8c029caa')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldWriteLong($entry + 0x0c, 0);
        $this->shouldReturn(0);
    }

    public function test_done(): void
    {
        $entry = $this->entry(4);

        $this->call('_nameEntryFadeOut_8c029caa')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldWriteLong($entry + 0x0c, -1);
        $this->shouldWriteLong($entry + 0x0c, 0);
        $this->shouldReturn(1);
    }
};
