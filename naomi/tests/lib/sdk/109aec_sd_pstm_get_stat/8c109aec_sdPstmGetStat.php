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
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdMidiGetStat'), $err);
        $this->shouldReturn($err);
    }

    public function test_gathers_the_slot_state(): void
    {
        $this->resolveSymbols();
        $port = $this->port();
        $stat = $this->alloc(28);

        $this->call('_sdPstmGetStat')->with($port, 1, $stat);

        $this->shouldWriteWord($stat, 0);
        $this->shouldWriteWord($stat + 8, 0);
        foreach ([['Err', 20], ['Flg', 24], ['Vol', 2], ['Pan', 3], ['Pitch', 6], ['FxLev', 4], ['DrctLev', 5], ['CurAdr', 16], ['TotalSmpFrame', 12]] as [$name, $off]) {
            $this->shouldCall('_sdPstmGet' . $name)->with($port, 1, $stat + $off)->andReturn(0);
        }
        $this->shouldReturn(0);
    }

    public function test_ignores_the_getters_errors(): void
    {
        $this->resolveSymbols();
        $port = $this->port();
        $stat = $this->alloc(28);

        $this->call('_sdPstmGetStat')->with($port, 0, $stat);

        $this->shouldWriteWord($stat, 0);
        $this->shouldWriteWord($stat + 8, 0);
        foreach ([['Err', 20], ['Flg', 24], ['Vol', 2], ['Pan', 3], ['Pitch', 6], ['FxLev', 4], ['DrctLev', 5], ['CurAdr', 16], ['TotalSmpFrame', 12]] as [$name, $off]) {
            $this->shouldCall('_sdPstmGet' . $name)->with($port, 0, $stat + $off)->andReturn(0x07000203);
        }
        $this->shouldReturn(0);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(false);

        $this->call('_sdPstmGetStat')->with($this->port(), 0, $this->alloc(28));

        $this->shouldTrap(0x0d000001);
    }

    public function test_fails_on_a_null_handle(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmGetStat')->with(0, 0, $this->alloc(28));

        $this->shouldTrap(0x07000103);
    }
};
