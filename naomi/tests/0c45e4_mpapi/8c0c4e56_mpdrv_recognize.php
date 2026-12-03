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

    public function test_sets_the_recognize_flag(): void
    {
        $this->resolveSymbols();

        $this->call('_mpdrv_recognize')->with(4);

        $this->shouldCall('_mpdrv_get_device')->with(4)->andReturn($this->mp + 0x28 + 4 * 44);
        $this->shouldWriteByte($this->mp + 0x28 + 4 * 44 + 13, 1);
    }
};
