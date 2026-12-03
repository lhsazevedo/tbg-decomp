<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const SND_MEM = 0x10000;

    private int $pstm;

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
        $this->pstm = $pstm + 0x2a0;
        $this->initUint8($this->pstm + 9, 2);
        $this->initUint8($this->pstm + 0x21c, 5);
        $this->initUint8($this->pstm + 0x21d, 9);
    }

    private function port(): int
    {
        $port = $this->alloc(4);
        $this->initUint8($port, 1);
        return $port;
    }

    private function shouldTrap(int $err): void
    {
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdPstmSetBasePrm'), $err);
        $this->shouldReturn($err);
    }

    private function shouldSetSlot(int $i, int $filter): void
    {
        $prm = $this->pstm + 0x0c + $i * 32;
        $this->shouldWriteLong($prm + 4, -20);
        $this->shouldWriteLong($prm, 100);
        $this->shouldWriteLong($prm + 8, 3);
        $this->shouldWriteLong($prm + 16, 50);
        $this->shouldWriteLong($prm + 20, 60);
        $this->shouldWriteWord($this->pstm + 0x20c + $i * 2, $filter);
        $this->shouldWriteByte($this->pstm + 0x214 + $i, 7);
    }

    public function test_sets_one_slot(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetBasePrm')->with($this->port(), 2, 100, -20, 3, 50, 60, 0x123, 7);

        // the filter level kept / 4
        $this->shouldSetSlot(2, 0x48);
        $this->shouldReturn(0);
    }

    public function test_sets_every_slot(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetBasePrm')->with($this->port(), -1, 100, -20, 3, 50, 60, -8, 7);

        for ($i = 0; $i < 4; $i++) {
            $this->shouldSetSlot($i, -2);
        }
        $this->shouldReturn(0);
    }

    public function test_keeps_a_filter_level_of_minus_1(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetBasePrm')->with($this->port(), 0, 100, -20, 3, 50, 60, -1, 7);

        $this->shouldSetSlot(0, -1);
        $this->shouldReturn(0);
    }

    public function test_fails_on_slot_4(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetBasePrm')->with($this->port(), 4, 100, -20, 3, 50, 60, 0, 7);

        $this->shouldTrap(0x03000001);
    }

    public function test_fails_on_slot_minus_2(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetBasePrm')->with($this->port(), -2, 100, -20, 3, 50, 60, 0, 7);

        $this->shouldTrap(0x03000001);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(false);

        $this->call('_sdPstmSetBasePrm')->with($this->port(), 0, 100, -20, 3, 50, 60, 0, 7);

        $this->shouldTrap(0x0d000001);
    }

    public function test_fails_on_a_null_handle(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetBasePrm')->with(0, 0, 100, -20, 3, 50, 60, 0, 7);

        $this->shouldTrap(0x07000103);
    }
};
