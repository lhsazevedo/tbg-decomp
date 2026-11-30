<?php

declare(strict_types=1);

// NAOMI_CHANGE_MOTOR_STATUS. njPrint's format and arguments are on the
// stack, which with() cannot check: only the location is.

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_prints_the_trouble_code()
    {
        $this->setSize('_var_motorLink_8c1742d8', 0x0c);

        $this->call('_FUN_8c023a4e')->with($this->addressOf('_var_motorLink_8c1742d8'));

        $this->shouldCall('_njPrint')->with((15 << 16) | 28);
    }
};
