<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_invalidates_the_entry(): void
    {
        $this->initUint32(0xf6000000 + (0x21 << 8), 0x7654a9ff);

        $this->call('_syMmuDeleteEntry')->with(0x21);

        $this->shouldWriteLong(0xf6000000 + (0x21 << 8), 0x7654a8ff);
        $this->shouldWriteLong(0xf7000000 + (0x21 << 8), 0);
    }

    public function test_ignores_an_invalid_page(): void
    {
        $this->call('_syMmuDeleteEntry')->with(0x40);
    }
};
