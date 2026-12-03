<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $wk;
    private int $stat;

    public function test_busy_lock(): void
    {
        $this->call('_FUN_8c0a684c')->with(1, 0);

        $this->shouldCall('_FUN_8c04be5c')->andReturn(1);
        $this->shouldReturn(4);
    }

    public function test_no_handle_while_busy(): void
    {
        $this->begin(0, 2);
        $this->end(1);
    }

    public function test_no_handle_while_idle(): void
    {
        $this->begin(0, 0);
        $this->end(0);
    }

    public function test_another_handle(): void
    {
        $this->begin(6, 3);
        $this->shouldWriteLong($this->stat, 5);
        $this->end(-1);
    }

    public function test_completed(): void
    {
        $this->begin(7, 3);
        $this->shouldWriteLong($this->stat + 8, 0x800);
        $this->shouldWriteLong($this->stat + 12, 0x55);
        $this->shouldWriteLong($this->wk + 4, 0);
        $this->end(2);
    }

    public function test_completed_with_error(): void
    {
        $this->begin(7, 3, 2, 9);
        $this->shouldWriteLong($this->stat + 8, 0x800);
        $this->shouldWriteLong($this->stat, 2);
        $this->shouldWriteLong($this->stat + 4, 9);
        $this->shouldWriteLong($this->stat + 12, 0x55);
        $this->shouldWriteLong($this->wk + 4, 0);
        $this->end(-1);
    }

    public function test_transferring(): void
    {
        $this->begin(7, 4);
        $this->shouldWriteLong($this->stat + 8, 0x800);
        $this->shouldWriteLong($this->stat + 12, 0x55);
        $this->end(3);
    }

    public function test_transferring_with_error(): void
    {
        $this->begin(7, 4, 2, 9);
        $this->shouldWriteLong($this->stat + 8, 0x800);
        $this->shouldWriteLong($this->stat, 2);
        $this->shouldWriteLong($this->stat + 4, 9);
        $this->shouldWriteLong($this->stat + 12, 0x55);
        $this->end(-1);
    }

    public function test_queued(): void
    {
        $this->begin(7, 2);
        $this->shouldWriteLong($this->stat + 8, 0x800);
        $this->shouldWriteLong($this->stat + 12, 0x55);
        $this->end(1);
    }

    public function test_running(): void
    {
        $this->begin(7, 1);
        $this->shouldWriteLong($this->stat + 8, 0x800);
        $this->shouldWriteLong($this->stat + 12, 0x55);
        $this->end(1);
    }

    public function test_idle(): void
    {
        $this->begin(7, 0);
        $this->end(0);
    }

    public function test_unknown_state(): void
    {
        $this->begin(7, 5);
        $this->end(0);
    }

    private function begin(int $gdch, int $s, int $err1 = 0, int $err2 = 0): void
    {
        $this->wk = $this->alloc(0x150);
        $this->initUint32($this->wk + 4, $s);
        $this->initUint32($this->wk + 16, $err1);
        $this->initUint32($this->wk + 20, $err2);
        $this->initUint32($this->wk + 92, 0x800);
        $this->initUint32($this->wk + 96, 0x55);
        $this->initUint32($this->wk + 120, 7);
        $this->stat = $this->alloc(16);

        $this->call('_FUN_8c0a684c')->with($gdch, $this->stat);

        $this->shouldCall('_FUN_8c04be5c')->andReturn(0);
        $this->shouldCall('_FUN_8c0a67c4')->andReturn($this->wk);
        $this->shouldWriteLong($this->stat, 0);
        $this->shouldWriteLong($this->stat + 4, 0);
        $this->shouldWriteLong($this->stat + 8, 0);
        $this->shouldWriteLong($this->stat + 12, 0);
    }

    private function end(int $ret): void
    {
        $this->shouldCall('_FUN_8c04be6a');
        $this->shouldReturn($ret & 0xffffffff);
    }
};
