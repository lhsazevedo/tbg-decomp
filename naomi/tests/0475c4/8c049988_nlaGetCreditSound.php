<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_none_queued(): void
    {
        $work = $this->addressOf('_var_8c252964');
        $this->initUint32($work + 0xb4, 3);
        $this->initUint32($work + 0xb8, 3);

        $this->call('_nlaGetCreditSound');
        $this->shouldReturn(0);
    }

    public function test_takes_the_next_sound(): void
    {
        $work = $this->addressOf('_var_8c252964');
        $this->initUint32($work + 0xb4, 2);
        $this->initUint32($work + 0xb8, 15);
        $this->initUint32($work + 0x74 + 15 * 4, 2);

        $this->call('_nlaGetCreditSound');
        $this->shouldWriteLong($work + 0xb8, 0);
        $this->shouldReturn(2);
    }
};
