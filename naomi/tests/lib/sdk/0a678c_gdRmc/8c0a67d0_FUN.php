<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $wk;

    public function test_busy_lock_fails(): void
    {
        $this->call('_FUN_8c0a67d0')->with(16, 0);

        $this->shouldCall('_FUN_8c04be5c')->andReturn(1);
        $this->shouldReturn(0);
    }

    public function test_command_in_progress_fails(): void
    {
        $this->work(1, 5);

        $this->call('_FUN_8c0a67d0')->with(16, 0);

        $this->shouldCall('_FUN_8c04be5c')->andReturn(0);
        $this->shouldCall('_FUN_8c0a67c4')->andReturn($this->wk);
        $this->shouldCall('_FUN_8c04be6a');
        $this->shouldReturn(0);
    }

    public function test_queues_the_command_with_its_params(): void
    {
        $this->queue(5, 6);
    }

    public function test_handle_skips_zero(): void
    {
        $this->queue(-1 & 0xffffffff, 1, true);
    }

    private function queue(int $gdch, int $next, bool $wraps = false): void
    {
        $this->work(0, $gdch);
        $this->initUint32($this->wk + 0x90 + 17 * 4, 2);
        $prm = $this->alloc(8);
        $this->initUint32($prm, 0x111);
        $this->initUint32($prm + 4, 0x222);

        $this->call('_FUN_8c0a67d0')->with(17, $prm);

        $this->shouldCall('_FUN_8c04be5c')->andReturn(0);
        $this->shouldCall('_FUN_8c0a67c4')->andReturn($this->wk);
        $this->shouldWriteLong($this->wk, 17);
        $this->shouldWriteLong($this->wk + 24, 0x111);
        $this->shouldWriteLong($this->wk + 28, 0x222);
        $this->shouldWriteLong($this->wk + 4, 2);
        if ($wraps) {
            $this->shouldWriteLong($this->wk + 120, 0);
        }
        $this->shouldWriteLong($this->wk + 120, $next);
        $this->shouldCall('_FUN_8c04be6a');
        $this->shouldReturn($next);
    }

    private function work(int $stat, int $gdch): void
    {
        $this->wk = $this->alloc(0x150);
        $this->initUint32($this->wk + 4, $stat);
        $this->initUint32($this->wk + 120, $gdch);
    }
};
