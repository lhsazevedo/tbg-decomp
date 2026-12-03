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

    public function test_stores_count(): void
    {
        $this->resolveSymbols();

        $this->call('_mpdrv_dreqcount')->with(0x5);

        $this->shouldWriteLong($this->mp + 0x10d8, 0x5);
    }
};
