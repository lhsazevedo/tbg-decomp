<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $regs;

    private function resolveSymbols(): void
    {
        $this->setSize('__mp', 4);
        $this->setSize('_syTmrGetCount', 4);
        $this->setSize('_syTmrDiffCount', 4);
        $mp = $this->alloc(0x10fc);
        $this->regs = $this->alloc(0x100);
        $this->initUint32($this->addressOf('__mp'), $mp);
        $this->initUint32($mp + 0x10f4, $this->regs);
    }

    private function shouldStopMaple(): void
    {
        $this->shouldWriteLong($this->regs + 0x18, 0);
        $this->shouldWriteLong($this->regs + 0x14, 0);
        $this->shouldWriteLong($this->regs + 0x10, 0);
        $this->shouldWriteLong($this->regs + 0x8c, 0x6155404f);
        $this->shouldWriteLong($this->regs + 0x80, 0xc3500000);
        $this->shouldWriteLong($this->regs + 0x04, 0x0cff0000);
    }

    public function test_dma_done(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->regs + 0x18, 0);

        $this->call('_mpdrv_exit');

        $this->shouldCall('_syTmrGetCount')->andReturn(100);
        $this->shouldStopMaple();
        $this->shouldCall('_syTmrGetCount')->andReturn(200);
        $this->shouldReturn(0);
    }

    public function test_dma_times_out(): void
    {
        $this->resolveSymbols();
        // busy until the stop clears it
        $this->initUint32($this->regs + 0x18, 1);

        $this->call('_mpdrv_exit');

        $this->shouldCall('_syTmrGetCount')->andReturn(100);
        $this->shouldCall('_syTmrGetCount')->andReturn(5000);
        $this->shouldCall('_syTmrDiffCount')->with(100, 5000)->andReturn(100000);
        $this->shouldCall('_syTmrGetCount')->andReturn(200000);
        $this->shouldCall('_syTmrDiffCount')->with(100, 200000)->andReturn(100001);
        $this->shouldStopMaple();
        // the stop cleared DMAST, so the second wait ends at once
        $this->shouldCall('_syTmrGetCount')->andReturn(300000);
        $this->shouldReturn(0);
    }
};
