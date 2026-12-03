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

    public function test_stores_mode(): void
    {
        $this->resolveSymbols();

        $this->call('_mpdrv_debugmode')->with(0x1);

        $this->shouldWriteLong($this->mp + 0x10c8, 0x1);
    }
};
