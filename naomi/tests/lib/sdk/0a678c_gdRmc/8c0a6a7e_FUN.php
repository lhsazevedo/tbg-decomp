<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $wk;

    public function test_another_handle_fails(): void
    {
        $this->begin(6, 0, 16, 1);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_already_aborting_fails(): void
    {
        $this->begin(7, 1, 16, 1);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_command_not_abortable_fails(): void
    {
        $this->begin(7, 0, 18, 1);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_aborts_a_running_read(): void
    {
        $this->begin(7, 0, 17, 2);
        $this->shouldWriteLong($this->wk + 112, 1);
        $this->shouldReturn(0);
    }

    public function test_completed_read_needs_no_abort(): void
    {
        $this->begin(7, 0, 28, 3);
        $this->shouldReturn(0);
    }

    private function begin(int $gdch, int $abort, int $cmd, int $stat): void
    {
        $this->wk = $this->alloc(0x150);
        $this->initUint32($this->wk, $cmd);
        $this->initUint32($this->wk + 4, $stat);
        $this->initUint32($this->wk + 112, $abort);
        $this->initUint32($this->wk + 120, 7);

        $this->call('_FUN_8c0a6a7e')->with($gdch);

        $this->shouldCall('_FUN_8c0a67c4')->andReturn($this->wk);
    }
};
