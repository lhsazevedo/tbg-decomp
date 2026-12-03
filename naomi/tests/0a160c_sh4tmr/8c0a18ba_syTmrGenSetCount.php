<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TSTR = 0xffd80004;
    private const TCOR2 = 0xffd80020;
    private const TCNT2 = 0xffd80024;

    public function test_counts_down_from_the_negated_count(): void
    {
        $this->initUint8(self::TSTR, 0x07);

        $this->call('_syTmrGenSetCount')->with(0x1234);

        $this->shouldWriteByte(self::TSTR, 0x03);
        $this->shouldWriteLong(self::TCOR2, 0xffffffff);
        $this->shouldWriteLong(self::TCNT2, 0x100000000 - 0x1234);
        $this->shouldWriteByte(self::TSTR, 0x07);
    }
};
