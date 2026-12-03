<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TSTR = 0xffd80004;
    private const TCR2 = 0xffd80028;

    private function setClock(int $clock, int $tpsc): void
    {
        $this->initUint8(self::TSTR, 0x07);
        $this->initUint16(self::TCR2, 0xffff);

        $this->call('_syTmrGenSetClock')->with($clock);

        $this->shouldWriteByte(self::TSTR, 0x03);
        $this->shouldWriteWord(self::TCR2, 0xfff8 | $tpsc);
        $this->shouldWriteByte(self::TSTR, 0x07);
    }

    public function test_p4(): void
    {
        $this->setClock(0, 0);
    }

    public function test_p16(): void
    {
        $this->setClock(1, 1);
    }

    public function test_p64(): void
    {
        $this->setClock(2, 2);
    }

    public function test_p256(): void
    {
        $this->setClock(3, 3);
    }

    public function test_p1024(): void
    {
        $this->setClock(4, 4);
    }

    public function test_unknown_clock_is_p64(): void
    {
        $this->setClock(5, 2);
    }
};
