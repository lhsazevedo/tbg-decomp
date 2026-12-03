<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_clears_the_interrupt(): void
    {
        $istnrm = $this->begin(0, 0);
        $this->shouldWriteLong($istnrm, 0x4000);
    }

    public function test_clears_the_interrupt_and_calls_back(): void
    {
        $func = $this->alloc(4);
        $istnrm = $this->begin($func, 0x1234);
        $this->shouldWriteLong($istnrm, 0x4000);
        $this->shouldCall($func)->with(0x1234);
    }

    private function begin(int $func, int $obj): int
    {
        $wk = $this->alloc(0x150);
        $regs = $this->alloc(0x800);
        $this->initUint32($wk + 88, $regs + 0x700);

        $this->call('_FUN_8c0a69e2')->with($func, $obj);

        $this->shouldCall('_FUN_8c0a67c4')->andReturn($wk);
        return $regs;
    }
};
