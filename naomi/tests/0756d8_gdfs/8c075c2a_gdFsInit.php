<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_goes_through_the_interface(): void
    {
        $this->call('_gdFsInit')->with(8, 0x8c300000, 64, 0x8c310000);

        $this->shouldCall('_gdFsInitOvl')->with(8, 0x8c300000, 64, 0x8c310000)->andReturn(-4 & 0xffffffff);
        $this->shouldReturn(-4 & 0xffffffff);
    }
};
