<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    private function work(int $nowWork): void
    {
        $wk = $this->alloc(0x1080);
        $dcf = $this->alloc(80);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk + 12, $dcf);
        $this->initUint32($dcf + 64, 0x8c301000);
        $this->initUint32($wk + 28, $nowWork);
    }

    public function test_polls_the_working_handle(): void
    {
        $this->work(0x8c302000);

        $this->call('_gdFsExecServerG');

        $this->shouldCall(0x8c301000);
        $this->shouldCall('_gdFsGetStatG');
    }

    public function test_nothing_working(): void
    {
        $this->work(0);

        $this->call('_gdFsExecServerG');

        $this->shouldCall(0x8c301000);
    }
};
