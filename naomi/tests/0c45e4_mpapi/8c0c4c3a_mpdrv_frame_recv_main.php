<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_updates_the_enabled_ports_devices(): void
    {
        $this->setSize('__mp', 4);
        $this->setSize('__mp_RootDeviceNo', 16);
        $this->setSize('_mpdrv_check_port', 4);
        $this->setSize('_mpdrv_make_devicedata', 4);
        $mp = $this->alloc(0x10fc);
        $this->initUint32($this->addressOf('__mp'), $mp);
        foreach ([0, 6, 12, 18] as $port => $dev) {
            $this->initUint32($this->addressOf('__mp_RootDeviceNo') + $port * 4, $dev);
        }
        for ($i = 0; $i < 24; $i++) {
            $this->initUint8($mp + 0xf90 + $i, 0);
        }
        // port B's root and its third expansion device, port D's root; port C off
        $this->initUint8($mp + 0xf90 + 6, ord('r'));
        $this->initUint8($mp + 0xf90 + 9, ord('e'));
        $this->initUint8($mp + 0xf90 + 13, ord('e'));
        $this->initUint8($mp + 0xf90 + 18, ord('r'));

        $this->call('_mpdrv_frame_recv_main');

        $this->shouldCall('_mpdrv_check_port')->with(1);
        $this->shouldCall('_mpdrv_make_devicedata')->with(6, 1);
        $this->shouldCall('_mpdrv_make_devicedata')->with(9, 1);
        $this->shouldCall('_mpdrv_check_port')->with(3);
        $this->shouldCall('_mpdrv_make_devicedata')->with(18, 3);
        $this->shouldReturn(0);
    }
};
