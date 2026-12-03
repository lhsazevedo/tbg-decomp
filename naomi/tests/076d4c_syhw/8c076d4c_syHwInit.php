<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_initializes_the_hardware_then_each_library(): void
    {
        $this->setSize('_syIntInit', 4);
        $this->setSize('_sySqInit', 4);
        $this->setSize('_syCacheInit_P2_', 4);
        $this->setSize('_FUN_8c0a75f4', 4);
        $this->setSize('_syTmrInit', 4);

        $this->call('_syHwInit');

        $this->shouldCall('_hwInit');
        $this->shouldCall('_syIntInit')->with(0, 0);
        $this->shouldCall('_sySqInit');
        $this->shouldCall($this->addressOf('_syCacheInit_P2_') | 0xa0000000)->with(0x105);
        $this->shouldCall('_FUN_8c0a75f4');
        $this->shouldCall('_syTmrInit');
    }
};
