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

    public function test_returns_the_change_flag(): void
    {
        $this->resolveSymbols();
        $this->initUint8($this->mp + 0x28 + 4 * 44 + 12, 1);

        $this->call('_mpdrv_ischanged')->with(4);

        $this->shouldCall('_mpdrv_get_device')->with(4)->andReturn($this->mp + 0x28 + 4 * 44);
        $this->shouldReturn(1);
    }
};
