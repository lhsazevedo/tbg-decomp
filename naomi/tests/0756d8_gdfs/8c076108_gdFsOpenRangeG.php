<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $hndtbl;

    private function work(int $used0, int $used1): void
    {
        $wk = $this->alloc(0x1080);
        $this->hndtbl = $this->alloc(2 * 84);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk, 2);
        $this->initUint32($wk + 24, $this->hndtbl);
        $this->initUint16($this->hndtbl + 76, $used0);
        $this->initUint16($this->hndtbl + 84 + 76, $used1);
    }

    public function test_opens_a_sector_range(): void
    {
        $this->work(0, 0);

        $this->call('_gdFsOpenRangeG')->with(0xb05e, 3);

        $this->shouldCall('_gdFsCreateHnG')->with($this->hndtbl, 0, 0xb05e, 3 * 2048);
        $this->shouldCall('_gdFsSetGlobalErrG')->with(0);
        $this->shouldReturn($this->hndtbl);
    }

    public function test_no_free_handle(): void
    {
        $this->work(1, 1);

        $this->call('_gdFsOpenRangeG')->with(0xb05e, 3);

        $this->shouldCall('_gdFsSetGlobalErrG')->with(-9 & 0xffffffff);
        $this->shouldReturn(0);
    }

    public function test_before_the_high_density_area(): void
    {
        $this->call('_gdFsOpenRangeG')->with(0xb05d, 3);

        $this->shouldCall('_gdFsSetGlobalErrG')->with(-32 & 0xffffffff);
        $this->shouldReturn(0);
    }
};
