<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $curdir;

    private function work(): void
    {
        $wk = $this->alloc(0x1080);
        $this->curdir = $this->alloc(16 + 3 * 44);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk + 16, $this->curdir);
    }

    public function test_fills_in_the_entrys_info(): void
    {
        $this->work();
        $ent = $this->curdir + 16 + 44;
        $this->initUint32($ent, 0xb000);
        $this->initUint32($ent + 4, 0x1234);
        $this->initUint8($ent + 8, 2);
        $info = $this->alloc(12);
        $name = $this->allocString("DATA");

        $this->call('_gdFsGetDirInfoG')->with($name, $info);

        $this->shouldCall('_gdFsSearchName')->with($name, $this->curdir, 0)->andReturn(2);
        // LSN to FAD
        $this->shouldWriteLong($info, 0xb096);
        $this->shouldWriteLong($info + 4, 0x1234);
        $this->shouldWriteByte($info + 8, 2);
        $this->shouldReturn(0);
    }

    public function test_not_found(): void
    {
        $this->work();
        $name = $this->allocString("DATA");

        $this->call('_gdFsGetDirInfoG')->with($name, 0x8c300000);

        $this->shouldCall('_gdFsSearchName')->with($name, $this->curdir, 0)->andReturn(0);
        $this->shouldReturn(-8 & 0xffffffff);
    }
};
