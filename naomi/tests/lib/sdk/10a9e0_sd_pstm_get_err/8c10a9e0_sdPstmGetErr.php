<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U16;

return new class extends TestCase {
    // sound-memory offset of the stream slot table, the read's local
    private const SND_MEM = 0x10000;
    private const VAL = 0xfffffc - 20;

    // port 1 of a two-port PCM stream work, its slots 5 and 9
    private function resolveSymbols(bool $init = true): void
    {
        $this->setSize('_sdgWrkPtr', 4);
        if (!$init) {
            $this->initUint32($this->addressOf('_sdgWrkPtr'), 0);
            return;
        }
        $wrk = $this->alloc(0x8c);
        $pstm = $this->alloc(0x2a0 * 2);
        $this->initUint32($this->addressOf('_sdgWrkPtr'), $wrk);
        $this->initUint32($wrk + 4, $pstm);
        $this->initUint32($wrk + 0x88, self::SND_MEM);
        $this->initUint8($pstm + 0x2a0 + 0x21c, 5);
        $this->initUint8($pstm + 0x2a0 + 0x21d, 9);
    }

    private function port(): int
    {
        $port = $this->alloc(4);
        $this->initUint8($port, 1);
        return $port;
    }

    private function shouldFail(int $err): void
    {
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdPstmGetErr'), $err);
        $this->shouldReturn($err);
    }

    public function test_reads_the_slot_state(): void
    {
        $this->resolveSymbols();
        $out = $this->alloc(4);
        $val = self::VAL;

        $this->call('_sdPstmGetErr')->with($this->port(), 1, $out);

        $this->shouldCall('_sdSndMemReadUint16')->with(self::SND_MEM + 0x1200 + 9 * 0x40 + 2, $val)->do(function () use ($val) {
            $this->memory->writeUInt16($val, U16::of(0x8001));
        })->andReturn(0);
        $this->shouldWriteLong($out, 32769);
        $this->shouldReturn(0);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(false);

        $this->call('_sdPstmGetErr')->with($this->port(), 0, $this->alloc(4));

        $this->shouldFail(0x0d000001);
    }

    public function test_fails_on_a_null_handle(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmGetErr')->with(0, 0, $this->alloc(4));

        $this->shouldFail(0x07000103);
    }

    public function test_fails_on_a_null_pointer(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmGetErr')->with($this->port(), 0, 0);

        $this->shouldFail(0x07000203);
    }

    public function test_fails_on_an_illegal_handle(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmGetErr')->with(-1, 0, $this->alloc(4));

        $this->shouldFail(0x07000102);
    }

    public function test_fails_on_an_illegal_pointer(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmGetErr')->with($this->port(), 0, -1);

        $this->shouldFail(0x07000202);
    }
};
