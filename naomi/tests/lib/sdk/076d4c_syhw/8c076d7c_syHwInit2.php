<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_initializes_chain_and_g2(): void
    {
        $this->setSize('_syChainInit', 4);
        $this->setSize('_syG2SysInit', 4);
        $this->setSize('_syG2DmaSetProtect', 4);

        $this->call('_syHwInit2');

        $this->shouldCall('_syChainInit');
        $this->shouldCall('_syG2SysInit')->with(0);
        $this->shouldCall('_syG2DmaSetProtect')->with(0x0c000000, 0x0dffffff);
    }
};
