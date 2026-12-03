<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_ram(): void
    {
        $this->call('_sySqStart')->with(0x8c123456);
        $this->shouldReturn(0xe0123456);
    }

    public function test_ta_fifo(): void
    {
        $this->call('_sySqStart')->with(0x10123456);
        $this->shouldReturn(0xe1123456);
    }

    public function test_ta_fifo_yuv(): void
    {
        $this->call('_sySqStart')->with(0xb0812345);
        $this->shouldReturn(0xe1812345);
    }
};
