<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_fills_the_driver_states_slot(): void
    {
        $this->setSize('__mp', 4);
        $mp = $this->alloc(0x10fc);
        $this->initUint32($this->addressOf('__mp'), $mp);
        // received: the second of the device's two slots
        $this->initUint32($mp + 0xfc0, 1);
        $func = $this->alloc(4);
        $slot = $this->addressOf('_kdgCbTbl') + (7 * 2 + 1) * 12;

        $this->call('_kdSetCallback')->with(7, $func, 0x41);

        $this->shouldWriteLong($slot + 8, $func);
        $this->shouldWriteLong($slot + 4, 0x41);
        $this->shouldWriteLong($slot, 7);
        $this->shouldReturn(0);
    }
};
