<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function keys(int $time, int $runTime): int
    {
        $keys = $this->alloc(0x18);
        $this->initUint32($keys + 16, $time);
        $this->initUint32($keys + 20, $runTime);
        return $keys;
    }

    public function test_a_longer_run_ranks_higher(): void
    {
        $this->call('_compareTime_8c024758')->with($this->keys(4, 5));

        $this->shouldReturn(1);
    }

    public function test_so_does_a_tie(): void
    {
        $this->call('_compareTime_8c024758')->with($this->keys(5, 5));

        $this->shouldReturn(1);
    }

    public function test_a_shorter_one_does_not(): void
    {
        $this->call('_compareTime_8c024758')->with($this->keys(5, 4));

        $this->shouldReturn(0);
    }
};
