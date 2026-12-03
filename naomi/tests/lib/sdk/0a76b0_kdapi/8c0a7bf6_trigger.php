<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $mp;
    private int $device;
    private int $info;
    private int $data;

    private function resolveSymbols(): void
    {
        $this->setSize('__mp', 4);
        $this->mp = $this->alloc(0x10fc);
        $this->initUint32($this->addressOf('__mp'), $this->mp);
        $this->device = $this->alloc(0x18);
        $this->info = $this->alloc(0x78);
        $this->data = $this->alloc(0x10);
    }

    /* A light gun on the device, its trigger bit as given */
    private function initGun(int $trigger): void
    {
        $this->initUint32($this->info, 0x80);
        $this->initUint8($this->device + 2, 0);
        $this->initUint8($this->device + 4, 0x08);
        $this->initUint32($this->device + 8, $this->data);
        $this->initUint8($this->data + 8, 0xf0 | $trigger);
    }

    private function shouldReadPort(int $port, int $device): void
    {
        $this->shouldCall('_kdGetDevice')->with($device)->andReturn($this->device);
        $this->shouldCall('_kdGetDeviceInfo')->with($device)->andReturn($this->info);
    }

    public function test_no_gun_port(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0xfb0, 0);

        $this->call('_trigger');

        $this->shouldReturn(0);
    }

    public function test_released_on_port_c(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0xfb0, 1 << 2);
        $this->initUint8($this->addressOf('_kdgTriggerNew') + 2, 0x04);
        $this->initGun(0);

        $this->call('_trigger');

        $this->shouldReadPort(2, 12);
        $this->shouldWriteByte($this->addressOf('_kdgTriggerOld') + 2, 0x04);
        $this->shouldWriteByte($this->addressOf('_kdgTriggerNew') + 2, 0);
        $this->shouldReturn(3);
    }

    public function test_held_on_port_a(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0xfb0, 1 << 0);
        $this->initUint8($this->addressOf('_kdgTriggerNew'), 0);
        $this->initGun(0x04);

        $this->call('_trigger');

        $this->shouldReadPort(0, 0);
        $this->shouldWriteByte($this->addressOf('_kdgTriggerOld'), 0);
        $this->shouldWriteByte($this->addressOf('_kdgTriggerNew'), 0x04);
        $this->shouldReturn(0);
    }

    public function test_not_a_light_gun(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0xfb0, 1 << 3);
        $this->initUint8($this->addressOf('_kdgTriggerNew') + 3, 0x04);
        $this->initGun(0);
        $this->initUint32($this->info, 0x01);

        $this->call('_trigger');

        $this->shouldReadPort(3, 18);
        $this->shouldWriteByte($this->addressOf('_kdgTriggerOld') + 3, 0x04);
        $this->shouldReturn(0);
    }

    public function test_just_connected(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0xfb0, 1 << 1);
        $this->initUint8($this->addressOf('_kdgTriggerNew') + 1, 0x04);
        $this->initGun(0);
        $this->initUint8($this->device + 2, 1);

        $this->call('_trigger');

        $this->shouldReadPort(1, 6);
        $this->shouldWriteByte($this->addressOf('_kdgTriggerOld') + 1, 0x04);
        $this->shouldReturn(0);
    }
};
