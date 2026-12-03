<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $hndtbl;

    private function work(int $used0, int $used1): int
    {
        $wk = $this->alloc(0x1080);
        $this->hndtbl = $this->alloc(2 * 84);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk, 2);
        $this->initUint32($wk + 24, $this->hndtbl);
        $this->initUint16($this->hndtbl + 76, $used0);
        $this->initUint16($this->hndtbl + 84 + 76, $used1);
        return $wk;
    }

    public function test_opens_on_the_first_free_handle(): void
    {
        $this->work(1, 0);
        $dir = $this->alloc(16 + 2 * 44);
        $this->initUint32($dir + 16 + 44, 0xb000);
        $this->initUint32($dir + 16 + 44 + 4, 0x2345);
        $name = $this->allocString("FILE.BIN");

        $this->call('_gdFsOpenG')->with($name, $dir);

        $this->shouldCall('_gdFsSearchName')->with($name, $dir, 0)->andReturn(2);
        $this->shouldCall('_gdFsCreateHnG')->with($this->hndtbl + 84, 2, 0xb096, 0x2345);
        $this->shouldCall('_gdFsSetGlobalErrG')->with(0);
        $this->shouldReturn($this->hndtbl + 84);
    }

    public function test_current_directory_and_no_free_handle(): void
    {
        $wk = $this->work(1, 1);
        $this->initUint32($wk + 16, 0x8c310000);
        $name = $this->allocString("FILE.BIN");

        $this->call('_gdFsOpenG')->with($name, 0);

        $this->shouldCall('_gdFsSearchName')->with($name, 0x8c310000, 0)->andReturn(1);
        $this->shouldCall('_gdFsSetGlobalErrG')->with(-9 & 0xffffffff);
        $this->shouldReturn(0);
    }

    public function test_not_found(): void
    {
        $this->work(0, 0);
        $name = $this->allocString("FILE.BIN");

        $this->call('_gdFsOpenG')->with($name, 0x8c310000);

        $this->shouldCall('_gdFsSearchName')->with($name, 0x8c310000, 0)->andReturn(0);
        $this->shouldCall('_gdFsSetGlobalErrG')->with(-8 & 0xffffffff);
        $this->shouldReturn(0);
    }
};
