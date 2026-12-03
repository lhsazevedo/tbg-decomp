<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_asks_the_driver(): void
    {
        $this->setSize('_mpdrv_stat', 4);

        $this->call('_kdGetStatus')->with(7, 0x41);

        $this->shouldCall('_mpdrv_stat')->with(7, 0x41)->andReturn(1);
        $this->shouldReturn(1);
    }
};
