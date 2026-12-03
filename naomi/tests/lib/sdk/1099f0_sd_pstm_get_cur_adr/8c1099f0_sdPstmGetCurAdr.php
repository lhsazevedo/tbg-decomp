<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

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
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdPstmGetCurAdr'), $err);
        $this->shouldReturn($err);
    }

    // the slot's address (bytes) as its PCM type counts samples
    private function readsAdr(int $pcmType, int $raw, int $expected): void
    {
        $this->resolveSymbols();
        $this->initUint8($this->pstm + 0x218 + 1, 3);
        $this->initUint32($this->pstm + 0x220, $pcmType);
        $out = $this->alloc(4);
        $adr = 0xfffffc - 40;

        $this->call('_sdPstmGetCurAdr')->with($this->port(), 1, $out);

        $this->shouldCall('_sdSndMemReadSint32')->with(self::SND_MEM + 0x1200 + 9 * 0x40 + 0x1c, $adr)->do(function () use ($adr, $raw) {
            $this->memory->writeUInt32($adr, U32::of($raw & 0xffffffff));
        })->andReturn(0);
        // SPSR, ring buffer 3; its place goes unused
        $this->shouldCall('_sdSndMemGetBankStat')->with(0x52535053, 3, $adr + 8, $adr + 12)->andReturn(0);
        $this->shouldWriteLong($out, $expected);
        $this->shouldReturn(0);
    }

    public function test_doubles_a_16_bit_address(): void
    {
        $this->readsAdr(1, 0x1001, 0x2002);
    }

    public function test_keeps_an_8_bit_address(): void
    {
        $this->readsAdr(0, 0x1001, 0x1001);
    }

    public function test_halves_an_adpcm_address_toward_zero(): void
    {
        $this->readsAdr(2, -3, -1);
    }

    public function test_keeps_the_address_of_an_unknown_type(): void
    {
        $this->readsAdr(3, 0x1001, 0x1001);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(false);

        $this->call('_sdPstmGetCurAdr')->with($this->port(), 0, $this->alloc(4));

        $this->shouldTrap(0x0d000001);
    }

    public function test_fails_on_a_null_handle(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmGetCurAdr')->with(0, 0, $this->alloc(4));

        $this->shouldTrap(0x07000103);
    }

    public function test_fails_on_a_null_pointer(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmGetCurAdr')->with($this->port(), 0, 0);

        $this->shouldTrap(0x07000203);
    }
};
