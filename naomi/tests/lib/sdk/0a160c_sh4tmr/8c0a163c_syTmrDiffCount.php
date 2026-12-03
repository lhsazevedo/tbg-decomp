<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_difference(): void
    {
        $this->call('_syTmrDiffCount')->with(0x100, 0x350);

        $this->shouldReturn(0x250);
    }

    public function test_wraps(): void
    {
        $this->call('_syTmrDiffCount')->with(0xfffffff0, 0x10);

        $this->shouldReturn(0x20);
    }
};
