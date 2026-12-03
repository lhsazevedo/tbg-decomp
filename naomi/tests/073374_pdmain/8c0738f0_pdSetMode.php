<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_device_endian(): void
    {
        $this->call('_pdSetMode')->with(1);

        $this->shouldCall('_kdSetDriverMode')->with(5, 1);
    }
};
