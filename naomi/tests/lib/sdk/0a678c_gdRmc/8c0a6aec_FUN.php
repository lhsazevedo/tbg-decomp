<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

// The wait for the DMA to stop polls a register the test cannot change
// mid-run: past the stop request, untested.
return new class extends TestCase {
    // the lock's key, a local
    private const KEY = 0xfffff4;

    public function test_lock_taken_does_nothing(): void
    {
        $this->call('_FUN_8c0a6aec');

        $this->shouldCall('_FUN_8c0a7624')->with(self::KEY)->andReturn(-1 & 0xffffffff);
    }

    public function test_no_dma_running(): void
    {
        $regs = $this->begin(0);
        $this->shouldCall('_FUN_8c0a7668')->with(9);
    }

    public function test_stops_the_dma(): void
    {
        $regs = $this->begin(1);
        $this->shouldWriteLong($regs + 0x414, 0);
        $this->forceStop();
    }

    private int $wk;

    private function begin(int $dmaStarted): int
    {
        $this->wk = $this->alloc(0x150);
        $regs = $this->alloc(0x420);
        $this->initUint32($this->wk + 88, $regs);
        $this->initUint32($regs + 0x418, $dmaStarted);

        $this->call('_FUN_8c0a6aec');

        $key = self::KEY;
        $this->shouldCall('_FUN_8c0a7624')->with($key)->do(function () use ($key) {
            $this->memory->writeUInt32($key, U32::of(9));
        })->andReturn(0);
        $this->shouldCall('_FUN_8c0a67c4')->andReturn($this->wk);
        return $regs;
    }
};
