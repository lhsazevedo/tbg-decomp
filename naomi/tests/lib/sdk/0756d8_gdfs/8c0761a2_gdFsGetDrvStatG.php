<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    // dstat[2] on the stack
    private const DSTAT = 0xfffff0;

    private function getDrvStat(): int
    {
        $wk = $this->alloc(0x1080);
        $dcf = $this->alloc(80);
        $fn = $this->alloc(4);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk + 12, $dcf);
        $this->initUint32($dcf + 32, $fn);
        return $fn;
    }

    public function test_returns_the_drive_status(): void
    {
        $fn = $this->getDrvStat();

        $this->call('_gdFsGetDrvStatG');

        $dstat = self::DSTAT;
        $this->shouldCall($fn)->with($dstat)->do(function () use ($dstat) {
            $this->memory->writeUInt32($dstat, U32::of(6));
        })->andReturn(1);
        $this->shouldReturn(6);
    }

    public function test_cant_read(): void
    {
        $fn = $this->getDrvStat();

        $this->call('_gdFsGetDrvStatG');

        $this->shouldCall($fn)->with(self::DSTAT)->andReturn(0);
        $this->shouldReturn(-1 & 0xffffffff);
    }
};
