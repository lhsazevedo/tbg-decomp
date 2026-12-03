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
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdPstmSetDrctLev'), $err);
        $this->shouldReturn($err);
    }

    private function shouldSend(int $slotNo, int $err = 0): void
    {
        $cmd = $this->addressOf('_hostCmd');
        $this->shouldWriteLong($cmd, 43);
        $this->shouldWriteByte($cmd + 4, $slotNo);
        // -10 + 0x80
        $this->shouldWriteByte($cmd + 5, 0x76);
        $this->shouldCall('_sdHostCmdSet')->with($cmd)->andReturn($err);
    }

    public function test_sends_one_slot(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetDrctLev')->with($this->port(), 1, -10);

        $this->shouldSend(9);
        $this->shouldReturn(0);
    }

    public function test_sends_every_slot(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetDrctLev')->with($this->port(), -1, -10);

        $this->shouldSend(5);
        $this->shouldSend(9);
        $this->shouldReturn(0);
    }

    public function test_sends_nothing_for_a_slot_past_the_count(): void
    {
        $this->resolveSymbols();
        // loaded before the loop
        $this->setSize('_sdHostCmdSet', 4);

        $this->call('_sdPstmSetDrctLev')->with($this->port(), 2, -10);

        $this->shouldReturn(0);
    }

    public function test_goes_on_after_a_failed_send(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetDrctLev')->with($this->port(), -1, -10);

        // only the last send's result counts
        $this->shouldSend(5, 0x0b000003);
        $this->shouldSend(9);
        $this->shouldReturn(0);
    }

    public function test_fails_when_the_last_send_fails(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetDrctLev')->with($this->port(), -1, -10);

        $this->shouldSend(5);
        $this->shouldSend(9, 0x0b000003);
        $this->shouldTrap(0x0b000003);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(false);

        $this->call('_sdPstmSetDrctLev')->with($this->port(), 0, 0);

        $this->shouldTrap(0x0d000001);
    }

    public function test_fails_on_a_null_handle(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetDrctLev')->with(0, 0, 0);

        $this->shouldTrap(0x07000103);
    }
};
