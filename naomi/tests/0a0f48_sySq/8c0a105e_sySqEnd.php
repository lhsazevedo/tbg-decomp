<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_ram_in_p1(): void
    {
        $this->call('_sySqEnd')->with(0xe0123456);
        $this->shouldReturn(0x8c123456);
    }

    public function test_ta_fifo(): void
    {
        $this->call('_sySqEnd')->with(0xe1812345);
        $this->shouldReturn(0x10812345);
    }
};
