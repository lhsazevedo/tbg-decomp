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

    protected function isAsmObject(): bool
    {
        return str_contains($this->objectFile, '/asm/');
    }

    private function wheel(int $counter): int
    {
        $this->setSize('_njSetQuadTexture', 4);
        $this->setSize('_QuadSpriteDrawPadded_8c0275ac', 4);
        $this->useSheet();
        $wheel = $this->alloc(0x20);
        $this->initUint32($wheel + 0x08, 25);
        $this->initUint32($wheel + 0x0c, $counter);
        $this->initFloat($wheel + 0x14, 3.0);
        return $wheel;
    }

    private function shouldDraw(int $wheel, int $alpha, array $middle): void
    {
        // sp+0: NAOMI saves r8-r14 and pr, ours also fr13-fr15
        $sprite = $this->isAsmObject() ? 0xffffbc : 0xffffb0;
        $dim = max($alpha - 127, 0);
        for ($i = 0; $i < 9; $i++) {
            if ($i == 4) {
                foreach ($middle as [$write, $value]) {
                    $write($value);
                }
                $this->shouldCall('_njSetQuadTexture')->with(0, ($alpha << 24) | 0xffffff);
                $this->shouldWriteLong($sprite + 0x00, $this->sheet);
                $this->shouldWriteLong($sprite + 0x04, 3);
                $this->shouldWriteLong($sprite + 0x08, 29);
                $this->shouldWriteFloat($sprite + 0x0c, 280.0);
                $this->shouldWriteFloat($sprite + 0x10, 112.0);
                $this->shouldWriteFloat($sprite + 0x14, 0.2);
                $pad = $middle[count($middle) - 1][2];
                $this->shouldWriteFloat($sprite + 0x18, $pad);
                $this->shouldWriteFloat($sprite + 0x1c, $pad);
            } else {
                $this->shouldCall('_njSetQuadTexture')->with(0, ($dim << 24) | 0x808080);
                $this->shouldCall('_setupLetter_8c029920')->with($sprite, $wheel, $i);
            }
            $this->shouldCall('_QuadSpriteDrawPadded_8c0275ac')->with($sprite);
        }
    }

    public function test_middle_letter_grows(): void
    {
        $wheel = $this->wheel(0);

        $this->call('_wheelIdle_8c029a56')->with($wheel, 0, 0xff);

        $this->shouldDraw($wheel, 0xff, [
            [fn ($v) => $this->shouldWriteLong($wheel + 0x0c, $v), 1, 4.0],
            [fn ($v) => $this->shouldWriteFloat($wheel + 0x14, $v), 4.0, 4.0],
        ]);
    }

    public function test_middle_letter_shrinks(): void
    {
        $wheel = $this->wheel(10);

        $this->call('_wheelIdle_8c029a56')->with($wheel, 0, 0x40);

        $this->shouldDraw($wheel, 0x40, [
            [fn ($v) => $this->shouldWriteLong($wheel + 0x0c, $v), 11, 2.0],
            [fn ($v) => $this->shouldWriteFloat($wheel + 0x14, $v), 2.0, 2.0],
        ]);
    }

    public function test_pulse_restarts(): void
    {
        $wheel = $this->wheel(18);

        $this->call('_wheelIdle_8c029a56')->with($wheel, 0, 0x80);

        $this->shouldDraw($wheel, 0x80, [
            [fn ($v) => $this->shouldWriteLong($wheel + 0x0c, $v), 19, 3.0],
            [fn ($v) => $this->shouldWriteLong($wheel + 0x0c, $v), 0, 3.0],
        ]);
    }
};
