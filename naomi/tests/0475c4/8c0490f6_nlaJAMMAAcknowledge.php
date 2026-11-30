<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_acknowledge(): void
    {
        $this->setSize('_kdGetDevice', 4);
        $device = $this->alloc(12);
        $this->initUint32($device + 8, 0x8c100000);

        $this->call('_nlaJAMMAAcknowledge')->with(5);
        $this->shouldCall('_kdGetDevice')->with(0)->andReturn($device);
        $this->shouldReturn(0x8c100015);
    }
};
