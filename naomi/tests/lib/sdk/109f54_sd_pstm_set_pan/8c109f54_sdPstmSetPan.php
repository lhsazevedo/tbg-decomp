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
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdPstmSetPan'), $err);
        $this->shouldReturn($err);
    }

    // a slot's parameter in the target (0x8c), current (0x10c) or step (0x18c) set
    private function prm(int $set, int $i): int
    {
        return $this->pstm + $set + $i * 32 + 4;
    }

    public function test_sets_one_slot_at_once(): void
    {
        $this->resolveSymbols();
        $port = $this->port();

        $this->call('_sdPstmSetPan')->with($port, 1, -20, 0);

        $this->shouldWriteLong($this->prm(0x8c, 1), -5120);
        $this->shouldWriteLong($this->prm(0x10c, 1), -5120);
        $this->shouldWriteLong($this->prm(0x18c, 1), 0);
        $this->shouldCall('_sdDrvPstmSetPan')->with($port, 1, -20)->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_sets_every_slot_at_once(): void
    {
        $this->resolveSymbols();
        $port = $this->port();

        $this->call('_sdPstmSetPan')->with($port, -1, -20, 0);

        for ($i = 0; $i < 4; $i++) {
            $this->shouldWriteLong($this->prm(0x8c, $i), -5120);
            $this->shouldWriteLong($this->prm(0x10c, $i), -5120);
            $this->shouldWriteLong($this->prm(0x18c, $i), 0);
            $this->shouldCall('_sdDrvPstmSetPan')->with($port, $i, -20)->andReturn(0);
        }
        $this->shouldReturn(0);
    }

    public function test_takes_the_first_step_of_a_fade(): void
    {
        $this->resolveSymbols();
        $port = $this->port();
        $this->initUint32($this->prm(0x10c, 1), -0x100);
        $step = $this->prm(0x18c, 1);

        $this->call('_sdPstmSetPan')->with($port, 1, -20, 30);

        $this->shouldWriteLong($this->prm(0x8c, 1), -5120);
        $this->shouldCall('_sdUtilCalculationFade')->with(-0x100, -5120, 30, $step)->do(function () use ($step) {
            $this->memory->writeUInt32($step, U32::of(0xffffff80));
        })->andReturn(0);
        $this->shouldWriteLong($this->prm(0x10c, 1), -0x180);
        // / 256, toward zero
        $this->shouldCall('_sdDrvPstmSetPan')->with($port, 1, -1)->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_jumps_to_the_target_of_a_fade_with_no_step(): void
    {
        $this->resolveSymbols();
        $port = $this->port();
        $this->initUint32($this->prm(0x10c, 1), 0x1000);
        $this->initUint32($this->prm(0x18c, 1), 0);

        $this->call('_sdPstmSetPan')->with($port, 1, -20, 30);

        $this->shouldWriteLong($this->prm(0x8c, 1), -5120);
        $this->shouldCall('_sdUtilCalculationFade')->with(0x1000, -5120, 30, $this->prm(0x18c, 1))->andReturn(0);
        $this->shouldWriteLong($this->prm(0x10c, 1), -5120);
        $this->shouldCall('_sdDrvPstmSetPan')->with($port, 1, -20)->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_stops_at_a_failed_driver_call(): void
    {
        $this->resolveSymbols();
        $port = $this->port();

        $this->call('_sdPstmSetPan')->with($port, -1, -20, 0);

        $this->shouldWriteLong($this->prm(0x8c, 0), -5120);
        $this->shouldWriteLong($this->prm(0x10c, 0), -5120);
        $this->shouldWriteLong($this->prm(0x18c, 0), 0);
        $this->shouldCall('_sdDrvPstmSetPan')->with($port, 0, -20)->andReturn(0x03000001);
        $this->shouldTrap(0x03000001);
    }

    public function test_fails_on_a_negative_fade_time(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetPan')->with($this->port(), 1, -20, -1);

        // the target is already set
        $this->shouldWriteLong($this->prm(0x8c, 1), -5120);
        $this->shouldTrap(0x03000001);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(false);

        $this->call('_sdPstmSetPan')->with($this->port(), 0, 0, 0);

        $this->shouldTrap(0x0d000001);
    }

    public function test_fails_on_a_null_handle(): void
    {
        $this->resolveSymbols();

        $this->call('_sdPstmSetPan')->with(0, 0, 0, 0);

        $this->shouldTrap(0x07000103);
    }
};
