<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $pstm;

    // port 1 of a two-port PCM stream work, its slots 5 and 9
    private function resolveSymbols(bool $init = true, int $slotCount = 2): void
    {
        $this->setSize('_sdgWrkPtr', 4);
        if (!$init) {
            $this->initUint32($this->addressOf('_sdgWrkPtr'), 0);
            return;
        }
        $wrk = $this->alloc(8);
        $this->pstm = $this->alloc(0x2a0 * 2);
        $this->initUint32($this->addressOf('_sdgWrkPtr'), $wrk);
        $this->initUint32($wrk + 4, $this->pstm);
        $port1 = $this->pstm + 0x2a0;
        $this->initUint8($port1 + 9, $slotCount);
        $this->initUint8($port1 + 0x21c, 5);
        $this->initUint8($port1 + 0x21d, 9);
    }

    private function port(): int
    {
        $port = $this->alloc(4);
        $this->initUint8($port, 1);
        return $port;
    }

    private function shouldSend(int $slotNo, int $err = 0): void
    {
        $cmd = $this->addressOf('_hostCmd');
        $this->shouldWriteLong($cmd, 40);
        $this->shouldWriteByte($cmd + 4, $slotNo);
        // 0x100 + 0x8000
        $this->shouldWriteByte($cmd + 6, 0x00);
        $this->shouldWriteByte($cmd + 7, 0x81);
        $this->shouldCall('_sdHostCmdSet')->with($cmd)->andReturn($err);
    }

    private function shouldTrap(int $err): void
    {
        // Sega's passes the public function's address
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdPstmSetPitch'), $err);
        $this->shouldReturn($err);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(false);

        $this->call('_sdDrvPstmSetPitch')->with($this->port(), -1, 0x100);

        $this->shouldTrap(0x0d000001);
    }

    public function test_fails_on_a_null_port(): void
    {
        $this->resolveSymbols();

        $this->call('_sdDrvPstmSetPitch')->with(0, -1, 0x100);

        $this->shouldTrap(0x07000103);
    }

    public function test_fails_on_a_pitch_under_minus_6399(): void
    {
        $this->resolveSymbols();

        $this->call('_sdDrvPstmSetPitch')->with($this->port(), -1, -6400);

        $this->shouldTrap(0x03000001);
    }

    public function test_fails_on_a_pitch_over_6399(): void
    {
        $this->resolveSymbols();

        $this->call('_sdDrvPstmSetPitch')->with($this->port(), -1, 6400);

        $this->shouldTrap(0x03000001);
    }

    public function test_slot_minus_one_sets_every_slot(): void
    {
        $this->resolveSymbols();

        $this->call('_sdDrvPstmSetPitch')->with($this->port(), -1, 0x100);

        $this->shouldSend(5);
        $this->shouldSend(9);
        $this->shouldReturn(0);
    }

    public function test_sets_the_slot_given(): void
    {
        $this->resolveSymbols();

        $this->call('_sdDrvPstmSetPitch')->with($this->port(), 1, 0x100);

        $this->shouldSend(9);
        $this->shouldReturn(0);
    }

    public function test_a_port_without_slots_sends_nothing(): void
    {
        $this->resolveSymbols(true, 0);
        // loaded before the loop
        $this->setSize('_sdHostCmdSet', 4);

        $this->call('_sdDrvPstmSetPitch')->with($this->port(), -1, 0x100);

        $this->shouldReturn(0);
    }

    public function test_stops_at_a_host_command_error(): void
    {
        $this->resolveSymbols();

        $this->call('_sdDrvPstmSetPitch')->with($this->port(), -1, 0x100);

        $this->shouldSend(5, 0x0a000001);
        $this->shouldTrap(0x0a000001);
    }
};
