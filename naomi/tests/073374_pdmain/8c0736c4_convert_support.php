<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_shifts_the_new_bits(): void
    {
        $this->call('_convert_support')->with(0xfc0003ff);
        $this->shouldReturn(0x003f0000);
    }

    public function test_old_format_udlr(): void
    {
        $this->call('_convert_support')->with(0x00020000);
        $this->shouldReturn(0xf0);
    }

    public function test_old_format_sabc(): void
    {
        $this->call('_convert_support')->with(0x00010000);
        $this->shouldReturn(0x0f);
    }
};
