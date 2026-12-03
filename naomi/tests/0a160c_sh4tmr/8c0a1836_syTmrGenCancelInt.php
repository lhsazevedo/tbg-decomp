<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TSTR = 0xffd80004;
    private const TCR2 = 0xffd80028;

    public function test_drops_the_interrupt_keeping_tmu2_running(): void
    {
        $this->initUint8(self::TSTR, 0x07);
        $this->initUint16(self::TCR2, 0xffff);

        $this->call('_syTmrGenCancelInt');

        $this->shouldWriteByte(self::TSTR, 0x03);
        // UNIE
        $this->shouldWriteWord(self::TCR2, 0xffdf);
        $this->shouldWriteByte(self::TSTR, 0x07);
    }
};
