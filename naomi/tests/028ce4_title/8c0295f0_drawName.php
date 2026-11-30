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

    private function entry(array $letters, int $blink): int
    {
        $this->setSize('_njSetQuadTexture', 4);
        $this->setSize('_QuadSpriteDraw_8c027660', 4);
        $this->useSheet();
        $entry = $this->alloc(0xc0);
        $this->initUint32($entry + 0x0c, 0x20);
        $this->initUint32($entry + 0x44, $blink);
        foreach ($letters as $i => $letter) {
            $this->initUint8($entry + 0xbc + $i, $letter & 0xff);
        }
        return $entry;
    }

    public function test_draws_the_letters_and_blinks_the_next_slot(): void
    {
        $entry = $this->entry([7, -1, -1], 0);

        $this->call('_drawName_8c0295f0')->with($entry);

        $this->shouldCopy('__quick_evn_mvn');
        $this->shouldCopy('__quick_evn_mvn');
        $this->shouldCall('_njSetQuadTexture')->with(0, 0x20ffffff);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 5, 0, 192.0, 400.0, 0.2);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 3, 7, 192.0, 304.0, 0.2);
        $this->shouldWriteLong($entry + 0x44, 1);
        $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 5, 0, 280.0, 400.0, 0.2);
    }

    public function test_blink_wraps(): void
    {
        $entry = $this->entry([-1, -1, -1], 12);

        $this->call('_drawName_8c0295f0')->with($entry);

        $this->shouldCopy('__quick_evn_mvn');
        $this->shouldCopy('__quick_evn_mvn');
        $this->shouldCall('_njSetQuadTexture')->with(0, 0x20ffffff);
        $this->shouldWriteLong($entry + 0x44, 13);
        $this->shouldWriteLong($entry + 0x44, 0);
    }

    public function test_full_name(): void
    {
        $entry = $this->entry([1, 2, 3], 0);

        $this->call('_drawName_8c0295f0')->with($entry);

        $this->shouldCopy('__quick_evn_mvn');
        $this->shouldCopy('__quick_evn_mvn');
        $this->shouldCall('_njSetQuadTexture')->with(0, 0x20ffffff);
        foreach ([[1, 192.0, 192.0], [2, 280.0, 280.0], [3, 368.0, 360.0]] as [$letter, $slotX, $x]) {
            $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 5, 0, $slotX, 400.0, 0.2);
            $this->shouldCall('_QuadSpriteDraw_8c027660')->with($this->sheet, 3, $letter, $x, 304.0, 0.2);
        }
    }
};
