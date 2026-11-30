<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_stores_a_sum_in_b_and_copies_b_to_a(): void
    {
        $a = $this->alloc(0xf8);
        $b = $this->alloc(0xf8);
        $this->initUint32($this->addressOf('_var_8c252678'), $a);
        $this->initUint32($this->addressOf('_var_8c25267c'), $a);
        $this->initUint32($this->addressOf('_var_8c252680'), $b);

        $this->call('_FUN_8c047750');
        $this->shouldCall('_FUN_8c0475c4')->with($a + 8, 0xf0)->andReturn(0x5a5a1234);
        $this->shouldWriteLong($b, 0x1234);
        $this->shouldCall('_FUN_8c0476f8')->with($b, $a);
    }
};
