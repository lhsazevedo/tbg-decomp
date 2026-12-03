<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_asks_the_driver(): void
    {
        $this->setSize('_mpdrv_get_portstatus', 4);

        $this->call('_kdGetPortStatus')->with(2);

        $this->shouldCall('_mpdrv_get_portstatus')->with(2)->andReturn(0x8c0d0000);
        $this->shouldReturn(0x8c0d0000);
    }
};
