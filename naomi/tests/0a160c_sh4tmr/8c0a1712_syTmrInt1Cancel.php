<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TSTR = 0xffd80004;
    private const TCR1 = 0xffd8001c;

    public function test_stops_tmu1_and_its_interrupt(): void
    {
        $this->initUint8(self::TSTR, 0xff);
        $this->initUint16(self::TCR1, 0xffff);

        $this->call('_syTmrInt1Cancel');

        $this->shouldWriteByte(self::TSTR, 0xfd);
        // UNIE
        $this->shouldWriteWord(self::TCR1, 0xffdf);
    }
};
