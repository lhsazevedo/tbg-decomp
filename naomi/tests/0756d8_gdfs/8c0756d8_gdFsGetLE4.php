<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_reads_little_endian(): void
    {
        $p = $this->alloc(4);
        $this->initUint32($p, 0x8c3456f8);

        $this->call('_gdFsGetLE4')->with($p);

        $this->shouldReturn(0x8c3456f8);
    }
};
