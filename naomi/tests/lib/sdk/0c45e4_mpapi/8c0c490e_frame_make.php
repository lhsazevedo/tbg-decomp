<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $mp;

    private function resolveSymbols(): void
    {
        $this->setSize('__mp', 4);
        $this->setSize('_mpdrv_insertnop', 4);
        $this->setSize('_mpdrv_set_dreq_ns', 4);
        $this->setSize('_mpdrv_set_allstatreq_ns', 4);
        $this->setSize('_mpdrv_set_dreset_ns', 4);
        $this->setSize('_mpdrv_set_dkill_ns', 4);
        $this->setSize('_mpdrv_set_getcond_ns', 4);
        $this->setSize('_mpdrv_set_end_ns', 4);
        $this->mp = $this->alloc(0x10fc);
        $this->initUint32($this->addressOf('__mp'), $this->mp);
        for ($i = 0; $i < 24; $i++) {
            $this->initUint8($this->mp + 0xf90 + $i, 0);
        }
    }

    private function initDevice(int $dev, int $usercmd, int $nextcmd, int $function = 0): void
    {
        $this->initUint8($this->mp + 0xf90 + $dev, ord('e'));
        $this->initUint8($this->mp + 0x28 + $dev * 44 + 6, $usercmd);
        $this->initUint8($this->mp + 0x28 + $dev * 44 + 4, $nextcmd);
        $this->initUint32($this->mp + 0x44c + $dev * 120, $function);
    }

    public function test_queues_each_device_next_command(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0x10e4, 2);
        // NAOMI's driver leaves device 0 alone
        $this->initDevice(0, 0, 1);
        $this->initDevice(6, 0, 1);
        $this->initDevice(7, 0, 9, 0x3);
        $this->initDevice(8, 1, 1);
        $this->initDevice(12, 0, 2);
        $this->initDevice(13, 0, 3);
        $this->initDevice(14, 0, 4);
        $this->initDevice(15, 0, 0x0b);
        $this->initDevice(18, 0, 9, 0x2);

        $this->call('_frame_make');

        $this->shouldCall('_mpdrv_insertnop')->with(2);
        $this->shouldCall('_mpdrv_set_dreq_ns')->with(6);
        $this->shouldCall('_mpdrv_set_getcond_ns')->with(7, 1);
        $this->shouldCall('_mpdrv_set_allstatreq_ns')->with(12);
        $this->shouldCall('_mpdrv_set_dreset_ns')->with(13);
        $this->shouldCall('_mpdrv_set_dkill_ns')->with(14);
        $this->shouldCall('_mpdrv_set_getcond_ns')->with(18, 2);
        $this->shouldCall('_mpdrv_set_end_ns');
        $this->shouldReturn(0);
    }

    public function test_no_optimize_nops_no_devices(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0x10e4, 0);

        $this->call('_frame_make');

        $this->shouldCall('_mpdrv_set_end_ns');
        $this->shouldReturn(0);
    }
};
