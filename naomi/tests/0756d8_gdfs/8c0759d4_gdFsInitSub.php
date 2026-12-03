<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U8;

return new class extends TestCase {
    // dstat[2] on the stack
    private const DSTAT = 0xffffd4;

    private int $wk;
    private int $curdir;
    private int $syhn;

    private function work(int $vblk = 0, int $g1dmae = 0): void
    {
        $this->wk = $this->alloc(0x1080);
        $this->curdir = $this->alloc(16 + 44);
        $this->syhn = $this->alloc(84);
        $dcf = $this->alloc(80);
        $this->initUint32($this->addressOf('_gd_wk'), $this->wk);
        $this->initUint32($this->wk + 12, $dcf);
        $this->initUint32($this->wk + 16, $this->curdir);
        $this->initUint32($this->wk + 20, 0x8c301000);
        $this->initUint32($this->syhn, $this->wk);
        $this->initUint32($dcf + 28, 0x8c302000);
        $this->initUint32($dcf + 32, 0x8c302100);
        $this->initUint32($dcf + 76, 0x8c302200);
        $this->initUint32($this->addressOf('_gdl_chid_vblk'), $vblk);
        $this->initUint32($this->addressOf('_gdl_chid_g1dmae'), $g1dmae);
        if ($vblk && $g1dmae) {
            // its pool word is loaded either way
            $this->setSize('_syChainAddHandler', 4);
        }
    }

    private function handlers(): void
    {
        $this->shouldCall('_syChainAddHandler')->with(0x0900, $this->addressOf('_gdFsHdlExecServer'), 0x50, $this->wk)->andReturn(3);
        $this->shouldWriteLongTo('_gdl_chid_vblk', 3);
        $this->shouldCall('_syChainAddHandler')->with(0x0a40, $this->addressOf('_gdFsHdlG1DmaEnd'), 0x10, $this->wk)->andReturn(4);
        $this->shouldWriteLongTo('_gdl_chid_g1dmae', 4);
    }

    /** The system handle takes a request and waits for it. */
    private function request(int $gdch, int $ret): void
    {
        $this->shouldWriteLong($this->syhn + 60, $gdch);
        $this->shouldWriteWord($this->syhn + 80, 4);
        $this->shouldWriteLong($this->wk + 28, $this->syhn);
        $this->shouldCall('_gdFsWaitCompleteReq')->with($this->syhn)->andReturn($ret & 0xffffffff);
    }

    private function reset(int $ret, int $drv, int $disc): void
    {
        $this->shouldCall('_gdFsReopenHn')->with(0x8c301000, 0, 0, 0)->andReturn($this->syhn);
        $this->shouldCall(0x8c302000)->andReturn(7);
        $this->request(7, $ret);
        $dstat = self::DSTAT;
        $this->shouldCall(0x8c302100)->with($dstat)->do(function () use ($dstat, $drv, $disc) {
            $this->memory->writeUInt32($dstat, U32::of($drv));
            $this->memory->writeUInt32($dstat + 4, U32::of($disc));
        })->andReturn(1);
    }

    public function test_mounts_the_disc(): void
    {
        $this->work();
        $buf = $this->wk + 64;
        $ver = $this->addressOf('_gdg_gdcver');
        // the root directory's entry count
        $this->initUint32($this->curdir, 5);

        $this->call('_gdFsInitSub');

        $this->handlers();
        $this->reset(0, 2, 0x80);
        $this->shouldCall('_gdFsReopenHn')->with(0x8c301000, 0, 0, 0)->andReturn($this->syhn);
        $this->shouldWriteLong($this->wk + 44, 0);
        $this->shouldCall(0x8c302200)->with($ver)->do(function () use ($ver) {
            foreach (str_split("GDC Version 1.01") as $i => $c) {
                $this->memory->writeUInt8($ver + $i, U8::of(ord($c)));
            }
        })->andReturn(8);
        $this->request(8, 0);
        $this->shouldWriteLong($this->wk + 44, 0x10000);
        $this->shouldWriteLong($this->wk + 44, 0x10000);
        $this->shouldWriteLong($this->wk + 44, 0x10001);
        $this->shouldCall('_gdFsReadWG')->with(0xb06e, 1, $buf)->andReturn(0);
        $this->shouldCall('_gdFsCheckMedia')->with($buf)->andReturn(1);
        $this->shouldCall('_gdFsGetLE4')->with($buf + 0x8c)->andReturn(0xb000);
        $this->shouldWriteLong($this->wk + 4, 0xb000);
        // LSN to FAD
        $this->shouldWriteLong($this->wk + 4, 0xb096);
        $this->shouldCall('_gdFsGetLE4')->with($buf + 0x84)->andReturn(0x40);
        $this->shouldWriteLong($this->wk + 8, 0x40);
        $this->shouldCall('_gdFsGetLE4')->with($buf + 0x9e)->andReturn(0xb010);
        $this->shouldCall('_gdFsGetLE4')->with($buf + 0xa6)->andReturn(0x800);
        $this->shouldWriteLong($this->curdir + 8, 0);
        $this->shouldCall('_gdFsGetDirEnt')->with($buf, 0xb0a6, $this->curdir, 0x800)->andReturn(0);
        $this->shouldWriteWord($this->wk + 56, 1);
        $this->shouldReturn(0);
    }

    public function test_tray_open(): void
    {
        $this->work(3, 4);

        $this->call('_gdFsInitSub');

        $this->reset(-29, 6, 0);
        $this->shouldReturn(-23 & 0xffffffff);
    }

    public function test_not_a_gd_rom(): void
    {
        $this->work(3, 4);

        $this->call('_gdFsInitSub');

        $this->reset(0, 2, 0x20);
        $this->shouldReturn(-5 & 0xffffffff);
    }

    public function test_reset_refused(): void
    {
        $this->work();

        $this->call('_gdFsInitSub');

        $this->handlers();
        $this->shouldCall('_gdFsReopenHn')->with(0x8c301000, 0, 0, 0)->andReturn($this->syhn);
        $this->shouldCall(0x8c302000)->andReturn(0);
        $this->shouldReturn(-2 & 0xffffffff);
    }

    public function test_pvd_not_iso9660(): void
    {
        $this->work(3, 4);
        $buf = $this->wk + 64;

        $this->call('_gdFsInitSub');

        $this->reset(0, 2, 0x80);
        $this->shouldCall('_gdFsReopenHn')->with(0x8c301000, 0, 0, 0)->andReturn($this->syhn);
        $this->shouldWriteLong($this->wk + 44, 0);
        $this->shouldCall(0x8c302200)->with($this->addressOf('_gdg_gdcver'))->andReturn(0);
        $this->shouldCall('_gdFsReadWG')->with(0xb06e, 1, $buf)->andReturn(0);
        $this->shouldCall('_gdFsCheckMedia')->with($buf)->andReturn(0);
        $this->shouldReturn(-5 & 0xffffffff);
    }
};
