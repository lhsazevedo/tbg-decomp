<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_runs_the_handshake_until_ready(): void
    {
        $this->initUint32($this->addressOf('_var_motorLink_8c1742d8'), 0);

        $this->call('_CabinetMotorUpdate_8c023d34');

        $this->shouldCall('_motorHandshake_8c023ca0');
    }

    public function test_then_input_checks_the_status(): void
    {
        $this->setSize('_FUN_8c023b74', 4);
        $this->initUint32($this->addressOf('_var_motorLink_8c1742d8'), 1);

        $this->call('_CabinetMotorUpdate_8c023d34');

        $this->shouldCall('_FUN_8c023b74');
    }
};
