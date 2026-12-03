<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_heap_goes_on_the_free_list(): void
    {
        $heap = $this->alloc(0x480);
        $start = ($heap + 1 + 31) & ~31;
        $base = $this->addressOf('_sygMallocBase');

        $this->call('_syMallocInit')->with($heap + 1, 0x41f);

        $this->shouldWriteLongTo('_brk', $start);
        $this->shouldWriteLongTo('_heapStart', $start);
        $this->shouldWriteLongTo('_heapSize', 0x400);
        $this->shouldWriteLongTo('_sygMallocFreep', $base);
        $this->shouldWriteLong($base, $base);
        $this->shouldWriteLong($base + 4, 0);
        $this->shouldCall('_syMallocChangeIF')->with(0);
        $this->shouldWriteLong($start + 4, 0x400 / 32);
        $this->shouldCall('_free')->with($start + 32);
    }
};
