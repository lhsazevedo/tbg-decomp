<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const TCNT2 = 0xffd80024;

    public function test_counts_up_from_the_down_counter(): void
    {
        $this->initUint32(self::TCNT2, 0x12345678);

        $this->call('_syTmrGenGetCount');

        $this->shouldReturn(0xffffffff - 0x12345678);
    }
};
