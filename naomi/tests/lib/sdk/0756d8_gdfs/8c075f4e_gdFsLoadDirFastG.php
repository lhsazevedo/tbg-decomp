<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_same_as_gdFsLoadDirG(): void
    {
        $this->call('_gdFsLoadDirFastG')->with(0x8c300000, 0x8c310000);

        $this->shouldCall('_gdFsLoadDirG')->with(0x8c300000, 0x8c310000)->andReturn(0x8c320000);
        $this->shouldReturn(0x8c320000);
    }
};
