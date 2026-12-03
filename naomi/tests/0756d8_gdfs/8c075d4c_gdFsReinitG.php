<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const HNDLIST = 0x1080;

    public function test_closes_every_handle_and_mounts_again(): void
    {
        $wk = $this->alloc(0x1080 + 2 * 84);
        $dcf = $this->alloc(80);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk, 1);
        $this->initUint32($wk + 12, $dcf);
        $this->initUint32($dcf, 0x8c301000);

        $this->call('_gdFsReinitG');

        for ($i = 0; $i < 2; $i++) {
            $this->shouldCall('_gdFsClose')->with($wk + self::HNDLIST + $i * 84);
        }
        $this->shouldCall(0x8c301000);
        // 1.07: istray stays as it was
        $this->shouldWriteWord($wk + 56, 0);
        $this->shouldWriteLong($wk + 32, 0);
        $this->shouldWriteLong($wk + 28, 0);
        $this->shouldWriteWord($wk + 58, 0);
        for ($i = 0; $i < 2; $i++) {
            $hp = $wk + self::HNDLIST + $i * 84;
            $this->shouldWriteWord($hp + 76, 0);
            $this->shouldWriteLong($hp, $wk);
        }
        $this->shouldWriteLong($wk + 20, $wk + self::HNDLIST);
        $this->shouldWriteLong($wk + 24, $wk + self::HNDLIST + 84);
        $this->shouldCall('_gdFsCreateHnG')->with($wk + self::HNDLIST, 0, 0, 0);
        $this->shouldCall('_gdFsInitSub')->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_not_initialized(): void
    {
        $this->initUint32($this->addressOf('_gd_wk'), 0);

        $this->call('_gdFsReinitG');

        $this->shouldReturn(-1 & 0xffffffff);
    }
};
