<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_runs_the_server(): void
    {
        $wk = $this->alloc(0x1080);
        $this->initUint32($wk + 32, 0);

        $this->call('_gdFsHdlExecServer')->with($wk);

        $this->shouldCall('_gdFsExecServerG');
    }

    public function test_not_during_a_status_poll(): void
    {
        $wk = $this->alloc(0x1080);
        $this->initUint32($wk + 32, 1);

        $this->call('_gdFsHdlExecServer')->with($wk);
    }
};
