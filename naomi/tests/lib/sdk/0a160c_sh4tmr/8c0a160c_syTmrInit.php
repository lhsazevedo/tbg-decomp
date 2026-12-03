<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TOCR = 0xffd80000;
    private const TSTR = 0xffd80004;
    private const TCOR0 = 0xffd80008;
    private const TCNT0 = 0xffd8000c;
    private const TCR0 = 0xffd80010;

    public function test_restarts_tmu0_free_running(): void
    {
        $this->initUint8(self::TSTR, 0xff);

        $this->call('_syTmrInit');

        $this->shouldWriteByte(self::TOCR, 0);
        $this->shouldWriteByte(self::TSTR, 0xfe);
        // no interrupt, P/64
        $this->shouldWriteWord(self::TCR0, 2);
        $this->shouldWriteLong(self::TCOR0, 0xffffffff);
        $this->shouldWriteLong(self::TCNT0, 0xffffffff);
        $this->shouldWriteByte(self::TSTR, 0xff);
    }
};
