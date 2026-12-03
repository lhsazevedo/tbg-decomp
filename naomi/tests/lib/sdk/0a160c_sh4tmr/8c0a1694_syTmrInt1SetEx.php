<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TOCR = 0xffd80000;
    private const TSTR = 0xffd80004;
    private const TCOR1 = 0xffd80014;
    private const TCNT1 = 0xffd80018;
    private const TCR1 = 0xffd8001c;
    private const UNF = 0x100;

    public function test_tmu1_already_running(): void
    {
        $this->initUint8(self::TSTR, 0x02);

        $this->call('_syTmrInt1SetEx')->with(0x1234, 0, 0, 3);

        $this->shouldReturn(0xffffffff);
    }

    public function test_without_a_callback_waits_out_the_count(): void
    {
        $this->initUint8(self::TSTR, 0x05);

        // nothing else sets UNF, so the clock brings it
        $this->call('_syTmrInt1SetEx')->with(0x1234, 0, 0, self::UNF | 3);

        $this->shouldWriteByte(self::TOCR, 0);
        $this->shouldWriteByte(self::TSTR, 0x05);
        $this->shouldWriteWord(self::TCR1, self::UNF | 3);
        $this->shouldWriteLong(self::TCOR1, 0x1234);
        $this->shouldWriteLong(self::TCNT1, 0x1234);
        $this->shouldWriteByte(self::TSTR, 0x07);
        $this->shouldWriteByte(self::TSTR, 0x05);
        $this->shouldWriteWord(self::TCR1, 3);
        $this->shouldReturn(0);
    }
};
