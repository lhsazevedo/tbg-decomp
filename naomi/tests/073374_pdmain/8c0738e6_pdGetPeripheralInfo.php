<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_kaede_s_device_info(): void
    {
        $this->call('_pdGetPeripheralInfo')->with(9);

        $this->shouldCall('_kdGetDeviceInfo')->with(9)->andReturn(0x1234);
        $this->shouldReturn(0x1234);
    }
};
