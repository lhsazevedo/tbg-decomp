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

    public function test_returns_the_lastsendaddr(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0x10b0, 0x8c123460);

        $this->call('_mpdrv_get_lastsendaddr');

        $this->shouldReturn(0x8c123460);
    }
};
