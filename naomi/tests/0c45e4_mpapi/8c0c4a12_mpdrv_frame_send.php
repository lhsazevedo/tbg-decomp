<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// Past these checks GETSMP's TAS.B, which sh4objtest does not simulate:
// the rest is untested.
return new class extends TestCase {
    private int $mp;
    private int $regs;

    private function resolveSymbols(): void
    {
        $this->setSize('__mp', 4);
        $this->setSize('__mp_SemaphoreAddress', 4);
        $this->mp = $this->alloc(0x10fc);
        $this->regs = $this->alloc(0x100);
        $this->initUint32($this->addressOf('__mp'), $this->mp);
        $this->initUint32($this->mp + 0x10f4, $this->regs);
        $this->initUint32($this->mp + 0xfc0, 1);
    }

    public function test_last_frame_not_received(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0xfc0, 0);

        $this->call('_mpdrv_frame_send');

        $this->shouldReturn(-3 & 0xffffffff);
    }

    public function test_dma_still_running(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->regs + 0x18, 1);

        $this->call('_mpdrv_frame_send');

        $this->shouldReturn(-1 & 0xffffffff);
    }
};
