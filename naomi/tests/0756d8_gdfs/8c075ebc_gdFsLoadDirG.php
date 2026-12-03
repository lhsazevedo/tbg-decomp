<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $wk;
    private int $curdir;

    private function work(): void
    {
        $this->wk = $this->alloc(0x1080);
        $this->curdir = $this->alloc(16 + 3 * 44);
        $this->initUint32($this->addressOf('_gd_wk'), $this->wk);
        $this->initUint32($this->wk + 4, 0xb100);
        $this->initUint32($this->wk + 8, 0x40);
        $this->initUint32($this->wk + 16, $this->curdir);
    }

    public function test_full_path_through_the_path_table(): void
    {
        $this->work();
        $name = $this->allocString("\\DATA");

        $this->call('_gdFsLoadDirG')->with($name, 0x8c300000);

        // the path table goes in the sector buffer's second half
        $this->shouldCall('_gdFsSearchPath')->with($this->wk + 64 + 64, 0xb100, 0x40, $name)->andReturn(0xb000);
        $this->shouldCall('_gdFsGetDirEnt')->with($this->wk + 64, 0xb096, 0x8c300000, 0x800)->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_path_not_found(): void
    {
        $this->work();
        $name = $this->allocString("/DATA");

        $this->call('_gdFsLoadDirG')->with($name, 0x8c300000);

        $this->shouldCall('_gdFsSearchPath')->with($this->wk + 64 + 64, 0xb100, 0x40, $name)->andReturn(0);
        $this->shouldReturn(-8 & 0xffffffff);
    }

    public function test_subdirectory_into_the_current_one(): void
    {
        $this->work();
        $ent = $this->curdir + 16 + 44;
        $this->initUint32($ent, 0xb000);
        $this->initUint32($ent + 4, 0x1000);
        $this->initUint8($ent + 8, 2);
        $name = $this->allocString("DATA");

        $this->call('_gdFsLoadDirG')->with($name, 0);

        $this->shouldCall('_gdFsSearchName')->with($name, $this->curdir, 0)->andReturn(2);
        $this->shouldCall('_gdFsGetDirEnt')->with($this->wk + 64, 0xb096, $this->curdir, 0x1000)->andReturn(-12 & 0xffffffff);
        $this->shouldReturn(-12 & 0xffffffff);
    }

    public function test_not_a_directory(): void
    {
        $this->work();
        $this->initUint8($this->curdir + 16 + 8, 0);
        $name = $this->allocString("DATA");

        $this->call('_gdFsLoadDirG')->with($name, 0x8c300000);

        $this->shouldCall('_gdFsSearchName')->with($name, $this->curdir, 0)->andReturn(1);
        $this->shouldReturn(-11 & 0xffffffff);
    }

    public function test_name_not_found(): void
    {
        $this->work();
        $name = $this->allocString("DATA");

        $this->call('_gdFsLoadDirG')->with($name, 0x8c300000);

        $this->shouldCall('_gdFsSearchName')->with($name, $this->curdir, 0)->andReturn(0);
        $this->shouldReturn(-8 & 0xffffffff);
    }
};
