<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_deletes_every_entry(): void
    {
        $this->setSize('_syMmuDeleteEntry', 4);
        $ram = $this->addressOf('_sygSqMmuWorkRAMEntry');
        $poly = $this->addressOf('_sygSqMmuTAFIFO_POLYEntry');
        $yuv = $this->addressOf('_sygSqMmuTAFIFO_YUVEntry');
        for ($i = 0; $i < 16; $i++) {
            $this->initUint32($ram + $i * 4, 0x10 + $i);
        }
        for ($i = 0; $i < 8; $i++) {
            $this->initUint32($poly + $i * 4, 0x20 + $i);
        }
        $this->initUint32($yuv, 0x28);

        $this->call('_sySqFinish');

        for ($i = 0; $i < 16; $i++) {
            $this->shouldCall('_syMmuDeleteEntry')->with(0x10 + $i);
        }
        for ($i = 0; $i < 8; $i++) {
            $this->shouldCall('_syMmuDeleteEntry')->with(0x20 + $i);
        }
        $this->shouldCall('_syMmuDeleteEntry')->with(0x28);
    }
};
