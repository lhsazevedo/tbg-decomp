<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_zeroed_by_words(): void
    {
        $mp = $this->alloc(32);

        $this->call('_syMalloc_default_calloc')->with(3, 4);

        $this->shouldCall('_malloc')->with(12)->andReturn($mp);
        $this->shouldWriteLong($mp, 0);
        $this->shouldWriteLong($mp + 4, 0);
        $this->shouldWriteLong($mp + 8, 0);
        $this->shouldReturn($mp);
    }

    // The byte loop restarts at the last word: only a size under 4 reaches it
    public function test_short_size_zeroed_again_by_bytes(): void
    {
        $mp = $this->alloc(32);

        $this->call('_syMalloc_default_calloc')->with(1, 3);

        $this->shouldCall('_malloc')->with(3)->andReturn($mp);
        $this->shouldWriteLong($mp, 0);
        $this->shouldWriteByte($mp, 0);
        $this->shouldWriteByte($mp + 1, 0);
        $this->shouldWriteByte($mp + 2, 0);
        $this->shouldReturn($mp);
    }

    public function test_malloc_failed(): void
    {
        $this->call('_syMalloc_default_calloc')->with(3, 4);

        $this->shouldCall('_malloc')->with(12)->andReturn(0);
        $this->shouldReturn(0);
    }
};
