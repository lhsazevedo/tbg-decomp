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

    public function test_completed(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0x28 + 2 * 44 + 32, 0x41);

        $this->call('_mpdrv_stat')->with(2, 0x41);

        $this->shouldCall('_mpdrv_get_device')->with(2)->andReturn($this->mp + 0x28 + 2 * 44);
        $this->shouldReturn(1);
    }

    public function test_not_completed(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0x28 + 2 * 44 + 32, 0x40);

        $this->call('_mpdrv_stat')->with(2, 0x41);

        $this->shouldCall('_mpdrv_get_device')->with(2)->andReturn($this->mp + 0x28 + 2 * 44);
        $this->shouldReturn(0);
    }
};
