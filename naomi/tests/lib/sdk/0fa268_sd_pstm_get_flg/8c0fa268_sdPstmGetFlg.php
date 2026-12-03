<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U8;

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
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdPstmGetFlg'), $err);
        $this->shouldReturn($err);
    }

    // the slot state's flags, through the callee's local
    private function readsFlags(int $raw, array $steps, array $writes): void
    {
        $this->resolveSymbols();
        foreach ($steps as $off => $v) {
            $this->initUint32($this->pstm + 0x18c + 32 + $off, $v);
        }
        $flg = $this->alloc(4);
        $val = 0xfffffc - 24;

        $this->call('_sdPstmGetFlg')->with($this->port(), 1, $flg);

        $this->shouldCall('_sdSndMemReadUint8')->with(self::SND_MEM + 0x1200 + 9 * 0x40, $val)->do(function () use ($val, $raw) {
            $this->memory->writeUInt8($val, U8::of($raw));
        })->andReturn(0);
        foreach ($writes as $w) {
            $this->shouldWriteLong($flg, $w);
        }
        $this->shouldReturn(0);
    }

    public function test_sets_the_fade_flags_of_fading_parameters(): void
    {
        // vol, pan, speed, pitch fades: 0x04, 0x10, 0x08, 0x20
        $this->readsFlags(0x81, [0 => 0x100, 4 => 0, 0x1c => 5, 0x18 => 0], [0x81, 0x85, 0x85, 0x8d, 0x8d]);
    }

    public function test_clears_the_fade_flags_of_settled_parameters(): void
    {
        $this->readsFlags(0xff, [0 => 0, 4 => 0, 0x1c => 0, 0x18 => 0], [0xff, 0xfb, 0xeb, 0xe3, 0xc3]);
    }

    public function test_sets_every_fade_flag(): void
    {
        $this->readsFlags(0x00, [0 => 1, 4 => -1, 0x1c => 1, 0x18 => -1], [0x00, 0x04, 0x14, 0x1c, 0x3c]);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(false);

        $this->call('_sdPstmGetFlg')->with($this->port(), 0, $this->alloc(4));

        $this->shouldTrap(0x0d000001);
    }

    public function test_fails_on_a_null_handle(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmGetFlg')->with(0, 0, $this->alloc(4));

        $this->shouldTrap(0x07000103);
    }

    public function test_fails_on_a_null_pointer(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmGetFlg')->with($this->port(), 0, 0);

        $this->shouldTrap(0x07000203);
    }
};
