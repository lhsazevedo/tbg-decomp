<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_empty(): void
    {
        $this->call('_FUN_8c0475c4')->with($this->alloc(4), 0);
        $this->shouldReturn(0xac78);
    }

    public function test_bytes(): void
    {
        $data = $this->alloc(8);
        foreach ([1, 2, 3, 0xff, 0x80] as $i => $v) {
            $this->initUint8($data + $i, $v);
        }

        $this->call('_FUN_8c0475c4')->with($data, 5);
        $this->shouldReturn(0x5027);
    }
};
