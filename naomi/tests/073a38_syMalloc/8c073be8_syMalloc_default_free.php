<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    /* Free list a -> b -> a (a below b), the rover at a */
    private function given(int $a, int $aSize, int $b, int $bSize): void
    {
        $this->initUint32($this->addressOf('_sygMallocFreep'), $a);
        $this->initUint32($a, $b);
        $this->initUint32($a + 4, $aSize);
        $this->initUint32($b, $a);
        $this->initUint32($b + 4, $bSize);
    }

    public function test_null(): void
    {
        $this->call('_syMalloc_default_free')->with(0);
    }

    public function test_between_blocks(): void
    {
        $heap = $this->alloc(0x400);
        $a = $heap;
        $bp = $heap + 0x100;
        $b = $heap + 0x200;
        $this->given($a, 1, $b, 1);
        $this->initUint32($bp + 4, 2);

        $this->call('_syMalloc_default_free')->with($bp + 32);

        $this->shouldWriteLong($bp, $b);
        $this->shouldWriteLong($a, $bp);
        $this->shouldWriteLongTo('_sygMallocFreep', $a);
    }

    public function test_merged_with_both_neighbours(): void
    {
        $heap = $this->alloc(0x400);
        $a = $heap;
        $bp = $heap + 0x100;
        $b = $heap + 0x200;
        $this->given($a, 8, $b, 1);
        $this->initUint32($bp + 4, 8);

        $this->call('_syMalloc_default_free')->with($bp + 32);

        $this->shouldWriteLong($bp + 4, 9);
        $this->shouldWriteLong($bp, $a);
        $this->shouldWriteLong($a + 4, 17);
        $this->shouldWriteLong($a, $a);
        $this->shouldWriteLongTo('_sygMallocFreep', $a);
    }

    public function test_past_the_last_block(): void
    {
        $heap = $this->alloc(0x400);
        $a = $heap;
        $b = $heap + 0x100;
        $bp = $heap + 0x200;
        $this->given($a, 1, $b, 1);
        $this->initUint32($bp + 4, 2);

        $this->call('_syMalloc_default_free')->with($bp + 32);

        $this->shouldWriteLong($bp, $a);
        $this->shouldWriteLong($b, $bp);
        $this->shouldWriteLongTo('_sygMallocFreep', $b);
    }
};
