<?php

declare(strict_types=1);

// NAOMI_CHANGE_MOTOR_STATUS: the link's phase picks the check.

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_phase_0_checks_the_status()
    {
        $this->runPhase(0, '_FUN_8c023ab8');
    }

    public function test_phase_1_prints_the_trouble_code()
    {
        $this->runPhase(1, '_FUN_8c023a4e');
    }

    private function runPhase(int $phase, string $check): void
    {
        $this->setSize('_var_motorLink_8c1742d8', 0x0c);
        $this->initUint32($this->addressOf('_var_motorLink_8c1742d8') + 4, $phase);

        $this->call('_FUN_8c023b74');

        $this->shouldCall($check)->with($this->addressOf('_var_motorLink_8c1742d8'));
    }
};
