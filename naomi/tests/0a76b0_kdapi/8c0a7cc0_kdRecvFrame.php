<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// A frame received reads Holly's SCANLINE (0xa05f810c), which sh4objtest does
// not map: past the driver's receive, that path is untested.
return new class extends TestCase {
    private int $mp;

    private function resolveSymbols(): void
    {
        $this->setSize('__mp', 4);
        $this->setSize('_mpdrv_frame_recv_pre', 4);
        $this->mp = $this->alloc(0x10fc);
        $this->initUint32($this->addressOf('__mp'), $this->mp);
    }

    public function test_semaphore_taken(): void
    {
        $this->resolveSymbols();

        $this->call('_kdRecvFrame');

        $this->shouldCall('_mpdrv_frame_recv_pre')->andReturn(-2 & 0xffffffff);
        $this->shouldWriteLong($this->mp + 0x10e8, 1);
        $this->shouldReturn(-2 & 0xffffffff);
    }

    public function test_frame_received(): void
    {
        $this->resolveSymbols();
        $this->setSize('_mpdrv_frame_recv_main', 4);

        $this->call('_kdRecvFrame');

        $this->shouldCall('_mpdrv_frame_recv_pre')->andReturn(0);
        $this->shouldCall('_mpdrv_frame_recv_main');
        $this->forceStop();
    }

    public function test_error_reported(): void
    {
        $this->resolveSymbols();
        $errFunc = $this->alloc(4);
        $this->initUint32($this->addressOf('_kdgErrFunc'), $errFunc);
        $this->initUint32($this->addressOf('_kdgSystemInfo') + 0x08, 99);

        $this->call('_kdRecvFrame');

        $this->shouldCall('_mpdrv_frame_recv_pre')->andReturn(-1 & 0xffffffff);
        $this->shouldCall($errFunc)->with(2, -8 & 0xffffffff, 99, -1 & 0xffffffff);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_error_without_handler(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_kdgErrFunc'), 0);

        $this->call('_kdRecvFrame');

        $this->shouldCall('_mpdrv_frame_recv_pre')->andReturn(-1 & 0xffffffff);
        $this->shouldReturn(-1 & 0xffffffff);
    }
};
