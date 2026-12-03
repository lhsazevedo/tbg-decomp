<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $mp;

    private function resolveSymbols(): void
    {
        $this->setSize('__mp', 4);
        $this->mp = $this->alloc(0x10fc);
        $this->initUint32($this->addressOf('__mp'), $this->mp);
    }

    public function test_keeps_bit_0(): void
    {
        $this->resolveSymbols();

        $this->call('_mpdrv_swapmode')->with(0x3);

        $this->shouldWriteLong($this->mp + 0x10c4, 0x1);
    }

    public function test_little_endian(): void
    {
        $this->resolveSymbols();

        $this->call('_mpdrv_swapmode')->with(0x2);

        $this->shouldWriteLong($this->mp + 0x10c4, 0x0);
    }
};
