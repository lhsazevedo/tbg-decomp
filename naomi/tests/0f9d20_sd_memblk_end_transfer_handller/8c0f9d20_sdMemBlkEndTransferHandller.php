<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // the frame's locals: next, dst_adr, num (0xfffffc - 8 saved - 16)
    private const NEXT = 0xffffe4;
    private const DST = 0xffffe8;
    private const NUM = 0xffffec;

    private int $wrk;
    private int $handle;

    private function resolveSymbols(int $mode = 0): void
    {
        $this->wrk = $this->alloc(0x80);
        $this->setSize('_sdgWrkPtr', 4);
        $this->initUint32($this->addressOf('_sdgWrkPtr'), $this->wrk);
        $this->initUint32($this->wrk + 0x5c, 6);
        $this->initUint32($this->wrk + 0x64, 1);
        $this->initUint32($this->wrk + 0x7c, $mode);
        $this->handle = $this->alloc(0x40);
        $this->initUint32($this->handle + 4, 2);
    }

    private function shouldFinish(int $queued): void
    {
        $this->shouldWriteLong($this->handle + 4, 1);
        $this->shouldCall('_sdMemBlkExecuteCallback')->with($this->handle);
        $this->shouldWriteLong($this->wrk + 0x64, 0);
        $this->shouldWriteLong($this->wrk + 0x5c, 7);
        $num = self::NUM;
        $this->shouldCall('_sdMemBlkQueueGetPushNum')->with($num)->do(function () use ($num, $queued) {
            $this->memory->writeUInt32($num, U32::of($queued));
        });
    }

    private function shouldPop(int $next, int $dst): void
    {
        [$at, $dstAt] = [self::NEXT, self::DST];
        $this->shouldCall('_sdMemBlkQueuePop')->with($at, $dstAt)->do(function () use ($at, $dstAt, $next, $dst) {
            $this->memory->writeUInt32($at, U32::of($next));
            $this->memory->writeUInt32($dstAt, U32::of($dst));
        });
    }

    public function test_ignores_a_block_already_finished(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->handle + 4, 1);

        $this->call('_sdMemBlkEndTransferHandller')->with($this->handle);
    }

    public function test_finishes_the_block_with_nothing_queued(): void
    {
        $this->resolveSymbols();

        $this->call('_sdMemBlkEndTransferHandller')->with($this->handle);

        $this->shouldFinish(0);
    }

    public function test_starts_the_next_block_by_cpu(): void
    {
        $this->resolveSymbols(0);

        $this->call('_sdMemBlkEndTransferHandller')->with($this->handle);

        $this->shouldFinish(2);
        $this->shouldPop(0x8c200000, 0x00801000);
        $this->shouldCall('_sdMemBlkCpuTransfer')->with(0x8c200000, 0x00801000);
    }

    public function test_starts_the_next_block_by_dma(): void
    {
        $this->resolveSymbols(1);

        $this->call('_sdMemBlkEndTransferHandller')->with($this->handle);

        $this->shouldFinish(1);
        $this->shouldPop(0x8c200040, 0x00802000);
        $this->shouldCall('_FUN_8c0c1fbc')->with(0x8c200040, 0x00802000);
    }

    public function test_starts_nothing_in_an_unknown_mode(): void
    {
        $this->resolveSymbols(2);

        $this->call('_sdMemBlkEndTransferHandller')->with($this->handle);

        $this->shouldFinish(1);
        $this->shouldPop(0x8c200040, 0x00802000);
    }
};
