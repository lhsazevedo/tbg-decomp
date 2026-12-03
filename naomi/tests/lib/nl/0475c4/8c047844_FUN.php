<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_stuck_at_minus_one(): void
    {
        $counter = $this->alloc(4);
        $this->initUint32($counter, 0xffffffff);

        $this->call('_FUN_8c047844')->with($counter);
        $this->shouldReturn(0);
    }

    public function test_counts_up(): void
    {
        $counter = $this->alloc(4);
        $this->initUint32($counter, 5);

        $this->call('_FUN_8c047844')->with($counter);
        $this->shouldWriteLong($counter, 6);
        $this->shouldReturn(6);
    }
};
