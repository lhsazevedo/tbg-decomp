<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $wk;
    private int $stat;

    public function test_busy_lock(): void
    {
        $this->call('_FUN_8c0a694a')->with(0);

        $this->shouldCall('_FUN_8c04be5c')->andReturn(1);
        $this->shouldReturn(4);
    }

    public function test_no_disc_while_running(): void
    {
        $this->begin(0, 7, 1);
        $this->shouldWriteLong($this->wk + 100, 7);
        $this->shouldWriteLong($this->stat, 7);
        $this->shouldWriteLong($this->wk + 100, 3);
        $this->shouldWriteLong($this->stat, 3);
        $this->media();
        $this->end();
    }

    public function test_open_while_idle(): void
    {
        $this->begin(0, 6, 0);
        $this->shouldWriteLong($this->wk + 100, 6);
        $this->shouldWriteLong($this->stat, 6);
        $this->shouldWriteLong($this->wk + 100, 1);
        $this->shouldWriteLong($this->stat, 1);
        $this->media();
        $this->end();
    }

    public function test_queued(): void
    {
        $this->begin(0, 1, 2);
        $this->shouldWriteLong($this->wk + 100, 3);
        $this->shouldWriteLong($this->stat, 3);
        $this->media();
        $this->end();
    }

    public function test_dma_in_progress(): void
    {
        $this->begin(1, 1, 0);
        $this->initUint32($this->wk + 104, 0x20);
        $this->shouldWriteLong($this->wk + 100, 3);
        $this->shouldWriteLong($this->stat, 3);
        $this->shouldWriteLong($this->stat + 4, 0x20);
        $this->end();
    }

    private function media(): void
    {
        $this->shouldWriteLong($this->wk + 104, 0x80);
        $this->shouldWriteLong($this->stat + 4, 0x80);
    }

    private function begin(int $dma, int $drvstat, int $s): void
    {
        $this->wk = $this->alloc(0x150);
        $this->initUint32($this->wk + 4, $s);
        $this->initUint32($this->wk + 12, $drvstat);
        $this->initUint32($this->wk + 124, $dma);
        $this->stat = $this->alloc(8);

        $this->call('_FUN_8c0a694a')->with($this->stat);

        $this->shouldCall('_FUN_8c04be5c')->andReturn(0);
        $this->shouldCall('_FUN_8c0a67c4')->andReturn($this->wk);
    }

    private function end(): void
    {
        $this->shouldCall('_FUN_8c04be6a');
        $this->shouldReturn(0);
    }
};
