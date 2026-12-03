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

    public function test_sets_mode_and_nop_count(): void
    {
        $this->resolveSymbols();

        $this->call('_mpdrv_optimize')->with(3);

        $this->shouldWriteLong($this->mp + 0x10e0, 3);
        $this->shouldWriteLong($this->mp + 0x10e4, 3);
    }
};
