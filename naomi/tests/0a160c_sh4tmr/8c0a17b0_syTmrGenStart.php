<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TOCR = 0xffd80000;
    private const TSTR = 0xffd80004;

    public function test_starts_tmu2(): void
    {
        $this->initUint8(self::TSTR, 0x01);

        $this->call('_syTmrGenStart');

        $this->shouldWriteByte(self::TOCR, 0);
        $this->shouldWriteByte(self::TSTR, 0x05);
    }
};
