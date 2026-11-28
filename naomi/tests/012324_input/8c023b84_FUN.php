<?php

declare(strict_types=1);

// NAOMI_CHANGE_MOTOR_STATUS. njPrint's format and arguments are on the
// stack, which with() cannot check: only the location is.

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_prints_the_network_error()
    {
        $link = $this->alloc(0x0c);

        $this->call('_FUN_8c023b84')->with($link);

        $this->shouldCall('_njPrint')->with((4 << 16) | 28);
    }
};
