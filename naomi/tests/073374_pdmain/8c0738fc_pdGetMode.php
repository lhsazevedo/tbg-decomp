<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_device_endian(): void
    {
        $this->call('_pdGetMode');

        $this->shouldCall('_kdGetDriverMode')->with(5)->andReturn(1);
        $this->shouldReturn(1);
    }
};
