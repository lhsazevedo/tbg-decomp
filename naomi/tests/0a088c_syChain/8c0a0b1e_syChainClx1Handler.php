<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// IRL4 reads Holly's status and mask registers (0xa05f6900), which
// sh4objtest cannot map: only the levels it leaves alone are tested.
return new class extends TestCase {
    public function test_irl6_is_left_alone(): void
    {
        $this->call('_syChainClx1Handler')->with(0x320);
    }

    public function test_irl2_is_left_alone(): void
    {
        $this->call('_syChainClx1Handler')->with(0x3a0);
    }
};
