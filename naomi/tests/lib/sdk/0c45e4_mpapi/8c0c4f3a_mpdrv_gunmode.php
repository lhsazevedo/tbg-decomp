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

    public function test_stores_the_request(): void
    {
        $this->resolveSymbols();

        $this->call('_mpdrv_gunmode')->with(0xf);

        $this->shouldWriteLong($this->mp + 0xfac, 0xf);
    }
};
