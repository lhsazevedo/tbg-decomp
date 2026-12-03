<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    private function work(): int
    {
        $wk = $this->alloc(0x1080);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk + 20, 0x8c301000);
        return $wk;
    }

    public function test_completes_the_system_handle_at_once(): void
    {
        $this->work();
        $hn = $this->alloc(84);

        $this->call('_gdFsReqDrvStatG');

        $this->shouldCall('_gdFsReopenHn')->with(0x8c301000, 0, 0, 0)->andReturn($hn);
        $this->shouldWriteLong($hn + 60, 0);
        $this->shouldWriteWord($hn + 80, 1);
        $this->shouldWriteWord($hn + 72, 0);
        $this->shouldReturn(0);
    }

    public function test_system_handle_busy(): void
    {
        $this->work();

        $this->call('_gdFsReqDrvStatG');

        $this->shouldCall('_gdFsReopenHn')->with(0x8c301000, 0, 0, 0)->andReturn(0);
        $this->shouldReturn(-13 & 0xffffffff);
    }
};
