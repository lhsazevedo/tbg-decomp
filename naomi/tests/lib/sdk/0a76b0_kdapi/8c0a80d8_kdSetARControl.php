<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $mp;
    private int $buf;

    private function resolveSymbols(): void
    {
        $this->setSize('__mp', 4);
        $this->setSize('_mpdrv_set_arctrl', 4);
        $this->mp = $this->alloc(0x10fc);
        $this->initUint32($this->addressOf('__mp'), $this->mp);
        $this->buf = $this->alloc(0x80);
    }

    public function test_no_missed_dma_end(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0x10e8, 0);

        $this->call('_kdSetARControl')->with(2, $this->buf);

        $this->shouldCall('_mpdrv_set_arctrl')->with(2, $this->buf)->andReturn(0x41);
        $this->shouldReturn(0x41);
    }

    public function test_receives_a_missed_dma_end(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0x10e8, 1);

        $this->call('_kdSetARControl')->with(2, $this->buf);

        $this->shouldCall('_mpdrv_set_arctrl')->with(2, $this->buf)->andReturn(-1 & 0xffffffff);
        $this->shouldCall('_kdRecvFrame');
        $this->shouldReturn(-1 & 0xffffffff);
    }
};
