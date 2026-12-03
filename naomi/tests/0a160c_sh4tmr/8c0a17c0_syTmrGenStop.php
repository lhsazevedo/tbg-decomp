<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TSTR = 0xffd80004;

    public function test_stops_tmu2(): void
    {
        $this->initUint8(self::TSTR, 0xff);

        $this->call('_syTmrGenStop');

        $this->shouldWriteByte(self::TSTR, 0xfb);
    }
};
