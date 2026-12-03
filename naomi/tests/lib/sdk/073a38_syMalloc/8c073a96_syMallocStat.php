<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_whole_and_biggest(): void
    {
        $base = $this->addressOf('_sygMallocBase');
        $a = $this->alloc(32);
        $b = $this->alloc(32);
        $this->initUint32($this->addressOf('_sygMallocFreep'), $base);
        $this->initUint32($base, $a);
        $this->initUint32($base + 4, 0);
        $this->initUint32($a, $b);
        $this->initUint32($a + 4, 5);
        $this->initUint32($b, $base);
        $this->initUint32($b + 4, 3);
        $whole = $this->alloc(4);
        $biggest = $this->alloc(4);

        $this->call('_syMallocStat')->with($whole, $biggest);

        // Sizes less each block's header
        $this->shouldWriteLong($whole, (4 + 2) * 32);
        $this->shouldWriteLong($biggest, 4 * 32);
    }
};
