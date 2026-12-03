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
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdPstmSetFxCh'), $err);
        $this->shouldReturn($err);
    }

    private function shouldSend(int $slotNo, int $ch, int $lev): void
    {
        $cmd = $this->addressOf('_hostCmd');
        $this->shouldWriteLong($cmd, 41);
        $this->shouldWriteByte($cmd + 4, $slotNo);
        $this->shouldWriteByte($cmd + 5, $ch);
        $this->shouldWriteByte($cmd + 6, $lev);
        $this->shouldCall('_sdHostCmdSet')->with($cmd)->andReturn(0);
    }

    public function test_sends_the_channel_and_level(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetFxCh')->with($this->port(), 0, 3, 0x10);

        $this->shouldSend(5, 3, 0x90);
        $this->shouldReturn(0);
    }

    public function test_caps_the_level_at_0xfe(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetFxCh')->with($this->port(), -1, 3, 127);

        $this->shouldSend(5, 3, 0xfe);
        $this->shouldSend(9, 3, 0xfe);
        $this->shouldReturn(0);
    }

    public function test_sends_channel_0_level_0xff_for_channel_minus_1(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetFxCh')->with($this->port(), 1, -1, 0x10);

        $this->shouldSend(9, 0, 0xff);
        $this->shouldReturn(0);
    }

    public function test_fails_when_the_send_fails(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetFxCh')->with($this->port(), 1, 3, 0x10);

        $cmd = $this->addressOf('_hostCmd');
        $this->shouldWriteLong($cmd, 41);
        $this->shouldWriteByte($cmd + 4, 9);
        $this->shouldWriteByte($cmd + 5, 3);
        $this->shouldWriteByte($cmd + 6, 0x90);
        $this->shouldCall('_sdHostCmdSet')->with($cmd)->andReturn(0x0b000003);
        $this->shouldTrap(0x0b000003);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(false);

        $this->call('_sdPstmSetFxCh')->with($this->port(), 0, 0, 0);

        $this->shouldTrap(0x0d000001);
    }

    public function test_fails_on_a_null_handle(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetFxCh')->with(0, 0, 0, 0);

        $this->shouldTrap(0x07000103);
    }
};
