<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_maps_the_latched_port(): void
    {
        $this->call('_pdGunGetLatchedPort');

        $this->shouldCall('_kdGetGunLatchedPort')->andReturn(2);
        $this->shouldReturn(12);
    }

    public function test_port_a_stays_0(): void
    {
        $this->call('_pdGunGetLatchedPort');

        $this->shouldCall('_kdGetGunLatchedPort')->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_error_passes_through(): void
    {
        $this->call('_pdGunGetLatchedPort');

        $this->shouldCall('_kdGetGunLatchedPort')->andReturn(-1 & 0xffffffff);
        $this->shouldReturn(-1 & 0xffffffff);
    }
};
