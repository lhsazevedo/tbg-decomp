<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_busy(): void
    {
        $vib = $this->addressOf('_pdgVib') + 28 * 2;
        $this->initUint32($vib, 1);

        $this->call('_pdVibEnumerateUnit')->with(2, $this->alloc(4), 0x77);

        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_starts_at_unit_1(): void
    {
        $vib = $this->start(0);
        $this->shouldCall('_kdSetGetMediaInfoEx')
            ->with(2, 0x100, 1, $this->addressOf('_pdVibEnumUnitCallback'))->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_no_vibrator(): void
    {
        $this->start(-2);
        $this->shouldReturn(-2 & 0xffffffff);
    }

    public function test_request_refused(): void
    {
        $vib = $this->start(0);
        $this->shouldCall('_kdSetGetMediaInfoEx')
            ->with(2, 0x100, 1, $this->addressOf('_pdVibEnumUnitCallback'))->andReturn(-1 & 0xffffffff);
        $this->shouldWriteLong($vib, 0);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    private function start(int $infoRet): int
    {
        $vib = $this->addressOf('_pdgVib') + 28 * 2;
        $func = $this->alloc(4);
        $this->initUint32($vib, 0);

        $this->call('_pdVibEnumerateUnit')->with(2, $func, 0x77);

        $this->shouldWriteLong($vib, 1);
        $this->shouldWriteLong($vib + 4, 0);
        $this->shouldWriteLong($vib + 8, 0x77);
        $this->shouldWriteLong($vib + 12, 0);
        $this->shouldWriteLong($vib + 16, $func);
        $this->shouldWriteLong($vib + 20, 1);
        $this->shouldCall('_pdVibGetInfo')->with(2, $vib + 24)->andReturn($infoRet & 0xffffffff);
        return $vib;
    }
};
