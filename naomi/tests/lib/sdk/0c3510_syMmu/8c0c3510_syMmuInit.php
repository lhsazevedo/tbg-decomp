<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_enables_the_mmu_ignoring_urb(): void
    {
        $this->call('_syMmuInit')->with(7);

        // MMUCR: URB 1, TI, AT
        $this->shouldWriteLong(0xff000010, 0x00040005);
    }
};
