<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TSTR = 0xffd80004;
    private const TCR1 = 0xffd8001c;

    public function test_stops_tmu1_and_calls_back(): void
    {
        $callback = $this->alloc(4);
        $param = $this->alloc(4);
        $this->initUint32($this->addressOf('_syTmrUser_handler1'), $callback);
        $this->initUint32($this->addressOf('_syTmrUser_param1'), $param);
        $this->initUint8(self::TSTR, 0xff);
        $this->initUint16(self::TCR1, 0xffff);

        $this->call('_syTmrInt1Handler');

        $this->shouldWriteByte(self::TSTR, 0xfd);
        // UNIE, then UNF
        $this->shouldWriteWord(self::TCR1, 0xffdf);
        $this->shouldWriteWord(self::TCR1, 0xfedf);
        $this->shouldCall($callback)->with($param);
    }
};
