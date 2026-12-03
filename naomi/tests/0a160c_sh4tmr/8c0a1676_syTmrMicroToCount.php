<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_1_28_us_a_count(): void
    {
        $this->call('_syTmrMicroToCount')->with(15801);

        // 15801 = 123 * 128 + 57
        $this->shouldReturn(123 * 100 + intdiv(57 * 100, 128));
    }
};
