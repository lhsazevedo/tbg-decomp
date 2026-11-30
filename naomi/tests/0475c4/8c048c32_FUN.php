<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function flag(int $sound, int $monitor): int
    {
        $flag = $this->alloc(20);
        $this->initUint32($flag + 4, $sound);
        $this->initUint32($flag + 8, $monitor);
        return $flag;
    }

    private function shouldReset(int $flag): void
    {
        $this->shouldWriteLong($flag, 0);
        $this->shouldWriteLong($flag + 4, 1);
        $this->shouldWriteLong($flag + 8, 0);
        $this->shouldWriteLong($flag + 12, 1);
    }

    public function test_valid_flags_are_kept(): void
    {
        $flag = $this->flag(1, 1);

        $this->call('_FUN_8c048c32')->with($flag);
        $this->shouldReturn(0);
    }

    public function test_a_bad_monitor_type_resets_them(): void
    {
        $flag = $this->flag(0, 2);

        $this->call('_FUN_8c048c32')->with($flag);
        $this->shouldReset($flag);
        $this->shouldReturn(1);
    }

    public function test_counts_both_bad_flags(): void
    {
        $flag = $this->flag(2, 5);

        $this->call('_FUN_8c048c32')->with($flag);
        $this->shouldReset($flag);
        $this->shouldReturn(2);
    }
};
