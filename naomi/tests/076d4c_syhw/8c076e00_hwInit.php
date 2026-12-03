<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// Holly's registers (0xa05f....) do not map: the sygHwRegs writes are untested.
return new class extends TestCase {
    public function test_clears_the_intc_priorities(): void
    {
        $this->call('_hwInit');

        $this->shouldWriteWord(0xffd00000, 0);
        $this->shouldWriteWord(0xffd00004, 0);
        $this->shouldWriteWord(0xffd00008, 0);
        $this->shouldWriteWord(0xffd0000c, 0);
        $this->forceStop();
    }
};
