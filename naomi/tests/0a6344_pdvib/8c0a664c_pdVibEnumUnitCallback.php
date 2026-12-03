<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    // unit and unitinfo, measured
    private int $unit = 0xffffe0;
    private int $unitinfo = 0xffffe4;
    private int $enumfunc;

    public function test_enumerates_the_next_unit(): void
    {
        $vib = $this->vib(3, 1);

        $this->callAndReport($vib, 0);
        $this->shouldWriteLong($vib + 20, 2);
        $this->shouldCall('_kdSetGetMediaInfoEx')
            ->with(6, 0x100, 2, $this->addressOf('_pdVibEnumUnitCallback'));
    }

    public function test_last_unit_stops(): void
    {
        $vib = $this->vib(2, 2);

        $this->callAndReport($vib, 0);
    }

    public function test_error_stops(): void
    {
        $vib = $this->vib(3, 1);

        $this->callAndReport($vib, -2);
    }

    private function vib(int $units, int $unit): int
    {
        $vib = $this->addressOf('_pdgVib') + 28 * 6;
        $this->enumfunc = $this->alloc(4);
        $this->initUint32($vib, 1);
        $this->initUint32($vib + 8, 0x55);
        $this->initUint32($vib + 16, $this->enumfunc);
        $this->initUint32($vib + 20, $unit);
        $this->initUint8($vib + 24, $units);
        return $vib;
    }

    private function callAndReport(int $vib, int $ret): void
    {
        $dev = $this->alloc(0x10);
        $info = $this->alloc(0x78);

        $this->call('_pdVibEnumUnitCallback')->with(6, 8, $dev, $info);

        $this->shouldWriteLong($vib, 0);
        $unit = $this->unit;
        $this->shouldCall('_pdVibSetUnitInfo')->with(6, 8, $dev, $info, $this->unitinfo, $this->unit)
            ->do(function () use ($unit) {
                $this->memory->writeUInt32($unit, U32::of(4));
            })
            ->andReturn($ret & 0xffffffff);
        $this->shouldCall($this->enumfunc)->with(4, $ret & 0xffffffff, $this->unitinfo, 0x55);
    }
};
