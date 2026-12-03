<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    private int $wk;

    private function work(int $istray): void
    {
        $this->wk = $this->alloc(0x1080);
        $this->initUint32($this->addressOf('_gd_wk'), $this->wk);
        $this->initUint32($this->wk + 52, $istray);
    }

    public function test_already_seen_open(): void
    {
        $this->work(1);

        $this->call('_gdFsIsTrayOpenG');

        $this->shouldReturn(1);
    }

    public function test_open(): void
    {
        $this->work(0);

        $this->call('_gdFsIsTrayOpenG');

        $this->shouldCall('_gdFsGetDrvStatG')->andReturn(6);
        $this->shouldWriteLong($this->wk + 52, 1);
        $this->shouldReturn(1);
    }

    public function test_busy_requests_the_status(): void
    {
        $this->work(0);

        $this->call('_gdFsIsTrayOpenG');

        $this->shouldCall('_gdFsGetDrvStatG')->andReturn(0);
        $this->shouldCall('_gdFsReqDrvStatG');
        $this->shouldReturn(0);
    }

    public function test_closed(): void
    {
        $this->work(0);

        $this->call('_gdFsIsTrayOpenG');

        $this->shouldCall('_gdFsGetDrvStatG')->andReturn(2);
        $this->shouldReturn(0);
    }
};
