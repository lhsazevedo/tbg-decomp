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

    public function test_returns_the_device_entry(): void
    {
        $this->resolveSymbols();

        $this->call('_mpdrv_get_device')->with(5);

        $this->shouldReturn($this->mp + 0x28 + 5 * 44);
    }
};
