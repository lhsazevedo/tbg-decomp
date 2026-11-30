<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_clears_it(): void
    {
        $this->setSize('_memset', 4);
        $map = $this->alloc(0x24);

        $this->call('_initStopMap_8c02ad18')->with($map, 2);

        $this->shouldCall('_memset')->with($map, 0, 0x24);
        $this->shouldWriteLong($map + 0x00, -1);
        $this->shouldWriteLong($map + 0x0c, 2);
        $this->shouldWriteLong($map + 0x20, 144);
    }
};
