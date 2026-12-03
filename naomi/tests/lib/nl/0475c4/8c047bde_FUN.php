<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_resums_and_copies(): void
    {
        $from = $this->addressOf('_var_8c2526d2');
        $to = $this->addressOf('_var_8c2526c0');

        $this->call('_FUN_8c047bde');
        $this->shouldCall('_FUN_8c0475c4')->with($from + 2, 16)->andReturn(0x5a5a1234);
        $this->shouldWriteWord($from, 0x1234);
        $this->shouldCall('_FUN_8c047b5c')->with($from, $to);
        $this->shouldCall('_FUN_8c048b1c');
    }
};
