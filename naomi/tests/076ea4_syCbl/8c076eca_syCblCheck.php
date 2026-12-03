<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_vga_cable_is_vga(): void
    {
        $this->check(0, 1, 1);
    }

    public function test_pal_broadcast_is_pal(): void
    {
        $this->check(2, 1, 2);
    }

    public function test_paln_broadcast_is_pal(): void
    {
        $this->check(3, 3, 2);
    }

    public function test_palm_broadcast_is_ntsc(): void
    {
        $this->check(3, 2, 0);
    }

    public function test_ntsc_broadcast_is_ntsc(): void
    {
        $this->check(2, 0, 0);
    }

    public function test_unknown_broadcast_is_ntsc(): void
    {
        $this->check(2, 4, 0);
    }

    private function check(int $cable, int $broadcast, int $cbl): void
    {
        $this->call('_syCblCheck');

        $this->shouldCall('_syCblCheckCable')->andReturn($cable);
        $this->shouldCall('_syCblCheckBroadcast')->andReturn($broadcast);
        $this->shouldReturn($cbl);
    }
};
