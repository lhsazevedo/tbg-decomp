<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

// An endless server loop: each test stops it after a few rounds.
return new class extends TestCase {
    private int $wk;

    public function test_runs_queued_commands_and_holds_unit_attention(): void
    {
        $this->init();
        $wk = $this->wk;

        // idle: queue a read
        $this->shouldCall('_FUN_8c04bdac')->do($this->queue(16));
        // runs it; it fails with unit attention
        $this->begin();
        $this->shouldCall('_FUN_8c04bca4')->with($this->wk + 24, $this->wk, 16)->do(function () use ($wk) {
            $this->memory->writeUInt32($wk + 16, U32::of(6));
        });
        $this->end(true);
        $this->shouldCall('_FUN_8c04bdac')->do($this->queue(17));
        // the next read fails at once
        $this->begin();
        $this->shouldWriteLong($this->wk + 16, 6);
        $this->end(true);
        $this->shouldCall('_FUN_8c04bdac')->do($this->queue(24));
        // INIT runs anyway
        $this->begin();
        $this->shouldCall('_FUN_8c04bca4')->with($this->wk + 24, $this->wk, 24);
        $this->end(false);
        $this->shouldCall('_FUN_8c04bdac');
        $this->forceStop();
    }

    // runs inside the simulator: queues a command in the work at $wk
    private function queue(int $cmd): \Closure
    {
        $wk = $this->wk;
        return function () use ($wk, $cmd) {
            $this->memory->writeUInt32($wk, U32::of($cmd));
            $this->memory->writeUInt32($wk + 4, U32::of(2));
        };
    }

    private function begin(): void
    {
        $this->shouldWriteLong($this->wk + 4, 1);
        $this->shouldWriteLong($this->wk + 16, 0);
        $this->shouldWriteLong($this->wk + 20, 0);
        $this->shouldWriteLong($this->wk + 92, 0);
    }

    private function end(bool $attention): void
    {
        $this->shouldWriteLong($this->wk + 4, 3);
        $this->shouldWriteLong($this->wk + 112, 0);
        if ($attention) {
            $this->shouldWriteLong($this->wk + 0x8c, 1);
        }
    }

    private function init(): void
    {
        $this->wk = $this->alloc(0x150);
        $regs = 0xa05f7000;

        $this->call('_FUN_8c0a6b44');

        $this->shouldCall('_FUN_8c0a67c4')->andReturn($this->wk);
        $this->shouldWriteLong($this->wk, 0);
        $this->shouldWriteLong($this->wk + 16, 0);
        $this->shouldWriteLong($this->wk + 20, 0);
        $this->shouldCall('_FUN_8c0a67ca')->andReturn($regs);
        $this->shouldWriteLong($this->wk + 88, $regs);
        foreach ([92 => 0, 96 => 0, 100 => 0, 104 => 0, 108 => 1, 112 => 0, 116 => 0, 120 => 1,
                  124 => 0, 128 => 0x2400, 132 => 0x800, 140 => 0, 12 => 1, 8 => 0xb06e] as $off => $v) {
            $this->shouldWriteLong($this->wk + $off, $v);
        }
        for ($i = 0; $i < 16; $i++) {
            $this->shouldWriteLong($this->wk + 24 + $i * 4, 0);
        }
        for ($i = 0; $i < 48; $i++) {
            $this->shouldWriteLong($this->wk + 0x90 + $i * 4, 0);
        }
        foreach ([16 => 4, 17 => 4, 27 => 1, 28 => 2, 40 => 1] as $cmd => $n) {
            $this->shouldWriteLong($this->wk + 0x90 + $cmd * 4, $n);
        }
        $this->shouldWriteLong($this->wk + 4, 0);
    }
};
