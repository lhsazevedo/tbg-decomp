<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_no_callback(): void
    {
        $vib = $this->addressOf('_pdgVib') + 28 * 3;
        $this->initUint32($vib + 12, 0);

        $this->call('_pdVibGetUnitInfoCallback')->with(3, 7, $this->alloc(0x10), $this->alloc(0x78));
    }

    public function test_reports_the_unit_info(): void
    {
        $vib = $this->addressOf('_pdgVib') + 28 * 3;
        $buf = $this->alloc(8);
        $func = $this->alloc(4);
        $dev = $this->alloc(0x10);
        $info = $this->alloc(0x78);
        $this->initUint32($vib + 4, $buf);
        $this->initUint32($vib + 8, 0x1234);
        $this->initUint32($vib + 12, $func);

        $this->call('_pdVibGetUnitInfoCallback')->with(3, 7, $dev, $info);

        $this->shouldCall('_pdVibSetUnitInfo')->with(3, 7, $dev, $info, $buf, 0)->andReturn(-2 & 0xffffffff);
        $this->shouldCall($func)->with(-2 & 0xffffffff, 0x1234);
    }
};
