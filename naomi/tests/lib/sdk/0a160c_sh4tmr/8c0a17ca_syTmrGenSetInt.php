<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TOCR = 0xffd80000;
    private const TSTR = 0xffd80004;
    private const TCR2 = 0xffd80028;
    private const UNF = 0x100;

    public function test_without_a_callback_runs_tmu2_once(): void
    {
        $this->initUint8(self::TSTR, 0x01);
        $this->initUint16(self::TCR2, self::UNF | 0x22);

        $this->call('_syTmrGenSetInt')->with(0, 0);

        $this->shouldWriteByte(self::TSTR, 0x01);
        $this->shouldWriteByte(self::TSTR, 0x01);
        $this->shouldWriteByte(self::TOCR, 0);
        $this->shouldWriteByte(self::TSTR, 0x05);
        $this->shouldWriteByte(self::TSTR, 0x01);
        $this->shouldWriteWord(self::TCR2, 0x22);
    }
};
