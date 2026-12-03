<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const HNDLIST = 0x1080;

    public function test_sets_up_the_work_area(): void
    {
        $this->initUint32($this->addressOf('_gd_wk'), 0);
        $wk = ($this->alloc(0x1080 + 2 * 84 + 31) + 31) & ~31;
        $dcf = $this->alloc(80);
        $this->initUint32($dcf, 0x8c301000);

        $this->call('_gdFsInitG')->with(1, $wk, 64, 0x8c310000, 0x8c320000);

        // Sega's gdFsGetGdDcf
        $this->shouldCall('_FUN_8c0a7084')->andReturn($dcf);
        $this->shouldCall(0x8c301000);
        $this->shouldWriteLongTo('_gd_wk', $wk);
        $this->shouldWriteWord($wk + 56, 0);
        $this->shouldWriteLong($wk + 32, 0);
        $this->shouldWriteLong($wk, 1);
        $this->shouldCall('_gdFsCreateDirhn')->with(0x8c310000, 64)->andReturn(0x8c330000);
        $this->shouldWriteLong($wk + 16, 0x8c330000);
        $this->shouldWriteLong($wk + 12, $dcf);
        $this->shouldWriteLong($wk + 28, 0);
        $this->shouldWriteWord($wk + 58, 0);
        $this->shouldWriteLong($wk + 36, 0);
        $this->shouldWriteLong($wk + 52, 0);
        $this->shouldWriteLong($wk + 60, 0x8c320000);
        // the system handle and max_open more
        for ($i = 0; $i < 2; $i++) {
            $hp = $wk + self::HNDLIST + $i * 84;
            $this->shouldWriteWord($hp + 76, 0);
            $this->shouldWriteLong($hp, $wk);
        }
        $this->shouldWriteLong($wk + 20, $wk + self::HNDLIST);
        $this->shouldWriteLong($wk + 24, $wk + self::HNDLIST + 84);
        $this->shouldCall('_gdFsCreateHnG')->with($wk + self::HNDLIST, 0, 0, 0);
        $this->shouldCall('_gdFsInitSub')->andReturn(-5 & 0xffffffff);
        $this->shouldReturn(-5 & 0xffffffff);
    }

    public function test_already_initialized(): void
    {
        $wk = $this->alloc(0x1080);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint16($wk + 56, 1);

        $this->call('_gdFsInitG')->with(1, 0x8c300000, 64, 0x8c310000, 0x8c320000);

        $this->shouldReturn(0);
    }

    public function test_work_area_not_32_byte_aligned(): void
    {
        $this->initUint32($this->addressOf('_gd_wk'), 0);

        $this->call('_gdFsInitG')->with(1, 0x8c300010, 64, 0x8c310000, 0x8c320000);

        $this->shouldReturn(-14 & 0xffffffff);
    }
};
