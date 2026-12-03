<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TSTR = 0xffd80004;
    private const TCR2 = 0xffd80028;

    public function test_stops_tmu2_and_calls_back(): void
    {
        $callback = $this->alloc(4);
        $param = $this->alloc(4);
        $this->initUint32($this->addressOf('_syTmrUser_handler2'), $callback);
        $this->initUint32($this->addressOf('_syTmrUser_param2'), $param);
        $this->initUint8(self::TSTR, 0xff);
        $this->initUint16(self::TCR2, 0xffff);

        $this->call('_syTmrInt2Handler');

        $this->shouldWriteByte(self::TSTR, 0xfb);
        // UNIE, then UNF
        $this->shouldWriteWord(self::TCR2, 0xffdf);
        $this->shouldWriteWord(self::TCR2, 0xfedf);
        $this->shouldCall($callback)->with($param);
    }
};
