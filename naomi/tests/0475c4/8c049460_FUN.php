<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_reads_the_two_id_strings(): void
    {
        $this->setSize('_njWaitVSync', 4);
        $this->setSize('_mpdrv_setcmd', 4);
        $this->setSize('_kdGetDevice', 4);
        $dst = $this->alloc(56);
        $device = $this->alloc(12);
        $data = $this->alloc(0x44);
        $this->initUint32($device + 8, $data);
        for ($i = 0; $i < 0x40; $i++) {
            $this->initUint8($data + $i, $i + 1);
        }

        $this->call('_FUN_8c049460')->with($dst);
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_mpdrv_setcmd')->with(0, 0x82, 0, 0, 0, 0)->andReturn(0xffffffff);
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_mpdrv_setcmd')->with(0, 0x82, 0, 0, 0, 0)->andReturn(2);
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_kdGetDevice')->with(0)->andReturn($device);
        for ($i = 0; $i < 28; $i++) {
            $this->shouldWriteByte($dst + $i, $i + 5);
        }
        for ($i = 0; $i < 28; $i++) {
            $this->shouldWriteByte($dst + 28 + $i, $i + 37);
        }
        $this->shouldReturn(0);
    }
};
