<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_mpdrv_optimize', 4);
        $this->setSize('_mpdrv_nopcount', 4);
        $this->setSize('_mpdrv_timeout', 4);
        $this->setSize('_mpdrv_speed', 4);
        $this->setSize('_mpdrv_dreqcount', 4);
        $this->setSize('_mpdrv_swapmode', 4);
        $this->setSize('_mpdrv_debugmode', 4);
        $this->setSize('_mpdrv_rootplay', 4);
        $this->setSize('_mpdrv_gunmode', 4);
        $this->setSize('_mpdrv_autoflash', 4);
    }

    public function test_optimize(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(0, 0x300);

        $this->shouldCall('_mpdrv_optimize')->with(0x300);
        $this->shouldReturn(0);
    }

    public function test_nopcount(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(1, 0x300);

        $this->shouldCall('_mpdrv_nopcount')->with(0x300);
        $this->shouldReturn(0);
    }

    public function test_timeout(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(2, 0x300);

        $this->shouldCall('_mpdrv_timeout')->with(0x300);
        $this->shouldReturn(0);
    }

    public function test_speed(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(3, 0x300);

        $this->shouldCall('_mpdrv_speed')->with(0x300);
        $this->shouldReturn(0);
    }

    public function test_dreqcount(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(4, 0x300);

        $this->shouldCall('_mpdrv_dreqcount')->with(0x300);
        $this->shouldReturn(0);
    }

    public function test_devendian(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(5, 0x300);

        $this->shouldCall('_mpdrv_swapmode')->with(0x300);
        $this->shouldReturn(0);
    }

    public function test_debug(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(6, 0x300);

        $this->shouldCall('_mpdrv_debugmode')->with(0x300);
        $this->shouldReturn(0);
    }

    public function test_rootplay(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(7, 0x300);

        $this->shouldCall('_mpdrv_rootplay')->with(0x300);
        $this->shouldReturn(0);
    }

    public function test_gunmode(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(8, 0x300);

        $this->shouldCall('_mpdrv_gunmode')->with(0x300);
        $this->shouldReturn(0);
    }

    public function test_autoflash(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(9, 0x300);

        $this->shouldCall('_mpdrv_autoflash')->with(0x300);
        $this->shouldReturn(0);
    }

    public function test_unknown_mode(): void
    {
        $this->resolveSymbols();

        $this->call('_kdSetDriverMode')->with(10, 0x300);

        $this->shouldReturn(-1 & 0xffffffff);
    }
};
