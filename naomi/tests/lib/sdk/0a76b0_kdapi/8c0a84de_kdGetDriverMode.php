<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_mpdrv_get_optimize', 4);
        $this->setSize('_mpdrv_get_nopcount', 4);
        $this->setSize('_mpdrv_get_timeout', 4);
        $this->setSize('_mpdrv_get_speed', 4);
        $this->setSize('_mpdrv_get_dreqcount', 4);
        $this->setSize('_mpdrv_get_swapmode', 4);
        $this->setSize('_mpdrv_get_debugmode', 4);
        $this->setSize('_mpdrv_get_rootplay', 4);
        $this->setSize('_mpdrv_get_gunmode', 4);
        $this->setSize('_mpdrv_get_autoflash', 4);
    }

    public function test_optimize(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(0);

        $this->shouldCall('_mpdrv_get_optimize')->andReturn(0x10);
        $this->shouldReturn(0x10);
    }

    public function test_nopcount(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(1);

        $this->shouldCall('_mpdrv_get_nopcount')->andReturn(0x11);
        $this->shouldReturn(0x11);
    }

    public function test_timeout(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(2);

        $this->shouldCall('_mpdrv_get_timeout')->andReturn(0x12);
        $this->shouldReturn(0x12);
    }

    public function test_speed(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(3);

        $this->shouldCall('_mpdrv_get_speed')->andReturn(0x13);
        $this->shouldReturn(0x13);
    }

    public function test_dreqcount(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(4);

        $this->shouldCall('_mpdrv_get_dreqcount')->andReturn(0x14);
        $this->shouldReturn(0x14);
    }

    public function test_devendian(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(5);

        $this->shouldCall('_mpdrv_get_swapmode')->andReturn(0x15);
        $this->shouldReturn(0x15);
    }

    public function test_debug(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(6);

        $this->shouldCall('_mpdrv_get_debugmode')->andReturn(0x16);
        $this->shouldReturn(0x16);
    }

    public function test_rootplay(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(7);

        $this->shouldCall('_mpdrv_get_rootplay')->andReturn(0x17);
        $this->shouldReturn(0x17);
    }

    public function test_gunmode(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(8);

        $this->shouldCall('_mpdrv_get_gunmode')->andReturn(0x18);
        $this->shouldReturn(0x18);
    }

    public function test_autoflash(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(9);

        $this->shouldCall('_mpdrv_get_autoflash')->andReturn(0x19);
        $this->shouldReturn(0x19);
    }

    public function test_unknown_mode(): void
    {
        $this->resolveSymbols();

        $this->call('_kdGetDriverMode')->with(-1 & 0xffffffff);

        $this->shouldReturn(-1 & 0xffffffff);
    }
};
