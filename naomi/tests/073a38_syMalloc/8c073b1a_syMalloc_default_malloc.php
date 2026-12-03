<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $base;

    /* Free list: base -> a -> base, the rover at base */
    private function given(int $a, int $size): void
    {
        $this->base = $this->addressOf('_sygMallocBase');
        $this->initUint32($this->addressOf('_sygMallocFreep'), $this->base);
        $this->initUint32($this->base, $a);
        $this->initUint32($this->base + 4, 0);
        $this->initUint32($a, $this->base);
        $this->initUint32($a + 4, $size);
    }

    public function test_exact_fit_unlinked(): void
    {
        $a = $this->alloc(3 * 32);
        $this->given($a, 3);

        // 64 bytes: 2 Headers and one for the header
        $this->call('_syMalloc_default_malloc')->with(64);

        $this->shouldWriteLong($this->base, $this->base);
        $this->shouldWriteLongTo('_sygMallocFreep', $this->base);
        $this->shouldReturn($a + 32);
    }

    public function test_tail_of_a_bigger_block(): void
    {
        $a = $this->alloc(10 * 32);
        $this->given($a, 10);

        $this->call('_syMalloc_default_malloc')->with(64);

        $this->shouldWriteLong($a + 4, 7);
        $this->shouldWriteLong($a + 7 * 32 + 4, 3);
        $this->shouldWriteLongTo('_sygMallocFreep', $this->base);
        $this->shouldReturn($a + 7 * 32 + 32);
    }

    public function test_none_big_enough(): void
    {
        $a = $this->alloc(2 * 32);
        $this->given($a, 2);

        $this->call('_syMalloc_default_malloc')->with(64);

        $this->shouldReturn(0);
    }
};
