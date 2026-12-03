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

    public function test_returns_the_autoflash(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0xfbc, 0xff00ff);

        $this->call('_mpdrv_get_autoflash');

        $this->shouldReturn(0xff00ff);
    }
};
