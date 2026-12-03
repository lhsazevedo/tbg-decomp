<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    // locals: size, scd (GD_DEC_SUBCODE), err[3]
    private const SIZE = 0xffffb8;
    private const SCD = 0xffffbc;
    private const ERR = 0xffffd4;

    private int $wk;
    private int $dcf;
    private int $hn;

    private function work(int $act): void
    {
        $this->wk = $this->alloc(0x1080);
        $this->dcf = $this->alloc(80);
        $this->hn = $this->alloc(84);
        $this->initUint32($this->addressOf('_gd_wk'), $this->wk);
        $this->initUint32($this->wk + 12, $this->dcf);
        $this->initUint32($this->dcf + 16, 0x8c301000);
        $this->initUint32($this->dcf + 36, 0x8c301100);
        $this->initUint32($this->wk + 28, $this->hn);
        $this->initUint32($this->wk + 36, 0);
        $this->initUint32($this->hn + 60, 0x55);
        $this->initUint16($this->hn + 72, $act);
        $this->initUint32($this->hn + 52, 0);
    }

    /** dcf_stat reports ret with err[] = $err. */
    private function stat(int $ret, array $err = []): void
    {
        $this->shouldWriteLong($this->wk + 32, 1);
        $at = self::ERR;
        $this->shouldCall(0x8c301000)->with(0x55, $at)->do(function () use ($at, $err) {
            foreach ($err as $i => $v) {
                $this->memory->writeUInt32($at + $i * 4, U32::of($v & 0xffffffff));
            }
        })->andReturn($ret);
    }

    private function done(int $ret): void
    {
        $this->shouldWriteLong($this->wk + 32, 0);
        $this->shouldReturn($ret & 0xffffffff);
    }

    private function idles(int $ret): void
    {
        $this->shouldWriteLong($this->wk + 28, 0);
        $this->shouldWriteWord($this->hn + 80, $ret);
        $this->shouldWriteLong($this->hn + 60, 0);
        $this->shouldWriteWord($this->hn + 72, 0);
    }

    public function test_no_working_handle(): void
    {
        $this->work(0);
        $this->initUint32($this->wk + 28, 0);

        $this->call('_gdFsGetStatG');

        $this->shouldWriteLong($this->wk + 32, 1);
        $this->shouldCall(0x8c301000)->with(0, self::ERR)->andReturn(0);
        $this->done(0);
    }

    public function test_read_completes(): void
    {
        $this->work(1);
        $this->initUint32($this->hn + 20, 0x1000);
        $this->initUint32($this->hn + 28, 0x800);
        $this->initUint32($this->hn + 36, 0x8c302000);
        $this->initUint32($this->hn + 40, 0x8c303000);

        $this->call('_gdFsGetStatG');

        $this->stat(1, [0x800]);
        $this->idles(1);
        $this->shouldWriteLong($this->hn + 24, 0x800);
        $this->shouldWriteLong($this->hn + 20, 0x1800);
        $this->shouldWriteWord($this->hn + 74, 2);
        $this->shouldCall(0x8c302000)->with(0x8c303000);
        $this->done(1);
    }

    public function test_gd_read_completes(): void
    {
        $this->work(4);
        $this->initUint32($this->hn + 20, 0x1000);
        $this->initUint32($this->hn + 28, 0x800);
        $this->initUint32($this->hn + 32, 0x600);

        $this->call('_gdFsGetStatG');

        $this->stat(1);
        $this->idles(1);
        $this->shouldWriteLong($this->hn + 24, 0x600);
        $this->shouldWriteLong($this->hn + 20, 0x1800);
        $this->shouldWriteWord($this->hn + 74, 2);
        $this->done(1);
    }

    public function test_subcode_decodes(): void
    {
        $this->work(7);
        $info = $this->alloc(20);
        $this->initUint32($this->hn + 8, $info);
        $scd = self::SCD;

        $this->call('_gdFsGetStatG');

        $this->stat(1);
        $this->idles(1);
        $this->shouldCall('_gdDecSubcode')->with($this->wk + 64, $scd)->do(function () use ($scd) {
            foreach ([3, 1, 2, 30, 0x41001234] as $i => $v) {
                $this->memory->writeUInt32($scd + $i * 4, U32::of($v));
            }
        })->andReturn(0);
        $this->shouldWriteLong($info, 3);
        $this->shouldWriteLong($info + 4, 1);
        $this->shouldWriteLong($info + 8, 2);
        $this->shouldWriteLong($info + 12, 30);
        $this->shouldWriteLong($info + 16, 0x001234);
        $this->done(1);
    }

    public function test_subcode_fails_to_decode(): void
    {
        $this->work(7);
        $this->initUint32($this->hn + 52, 0x8c302000);
        $this->initUint32($this->hn + 56, 0x8c303000);

        $this->call('_gdFsGetStatG');

        $this->stat(1);
        $this->idles(1);
        $this->shouldCall('_gdDecSubcode')->with($this->wk + 64, self::SCD)->andReturn(-3 & 0xffffffff);
        $this->shouldWriteWord($this->hn + 80, 5);
        $this->shouldWriteWord($this->hn + 82, -19 & 0xffff);
        $this->shouldWriteLong($this->hn + 68, 0);
        $this->shouldCall(0x8c302000)->with(0x8c303000, -19 & 0xffffffff);
        $this->done(1);
    }

    public function test_transfer_continues(): void
    {
        $this->work(1);
        $this->initUint32($this->hn + 32, 0x600);
        $size = self::SIZE;

        $this->call('_gdFsGetStatG');

        $this->stat(65);
        $this->shouldCall(0x8c301100)->with(0x55, $size)->do(function () use ($size) {
            $this->memory->writeUInt32($size, U32::of(0x200));
        })->andReturn(0);
        $this->shouldWriteWord($this->hn + 74, 0);
        $this->shouldWriteLong($this->hn + 24, 0x600);
        $this->done(65);
    }

    public function test_busy_reading(): void
    {
        $this->work(1);

        $this->call('_gdFsGetStatG');

        $this->stat(4, [0x400, 0, 2]);
        $this->shouldWriteLong($this->hn + 64, 2);
        $this->shouldWriteLong($this->hn + 24, 0x400);
        $this->done(4);
    }

    public function test_tray_opened(): void
    {
        $this->work(1);
        $this->initUint32($this->wk + 36, 0x8c302000);
        $this->initUint32($this->wk + 40, 0x8c303000);

        $this->call('_gdFsGetStatG');

        $this->stat(5, [-29, 0x3a]);
        $this->shouldWriteWord($this->hn + 80, 5);
        $this->shouldWriteWord($this->hn + 82, -29 & 0xffff);
        $this->shouldWriteLong($this->hn + 68, 0x3a);
        $this->shouldWriteLong($this->hn + 60, 0);
        $this->shouldWriteLong($this->wk + 28, 0);
        $this->shouldCall('_gdFsGetDrvStatG')->andReturn(6);
        $this->shouldWriteWord($this->hn + 82, -23 & 0xffff);
        $this->shouldWriteLong($this->wk + 52, 1);
        $this->shouldCall(0x8c302000)->with(0x8c303000, -23 & 0xffffffff);
        $this->done(5);
    }

    public function test_drive_checking(): void
    {
        $this->work(1);

        $this->call('_gdFsGetStatG');

        $this->stat(64, [-29, 0x104]);
        $this->shouldWriteWord($this->hn + 80, 64);
        $this->shouldWriteWord($this->hn + 82, -29 & 0xffff);
        $this->shouldWriteLong($this->hn + 68, 0x104);
        $this->shouldWriteLong($this->hn + 60, 0);
        $this->shouldWriteLong($this->wk + 28, 0);
        $this->shouldWriteWord($this->hn + 82, -37 & 0xffff);
        $this->done(64);
    }

    public function test_illegal_status(): void
    {
        $this->work(1);

        $this->call('_gdFsGetStatG');

        $this->stat(0x1ff);
        $this->shouldWriteWord($this->hn + 80, 0xff);
        $this->shouldWriteLong($this->hn + 60, 0);
        $this->shouldWriteLong($this->wk + 28, 0);
        $this->done(0x1ff);
    }
};
