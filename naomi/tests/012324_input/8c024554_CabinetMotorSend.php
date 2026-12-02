<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_queues_a_command(): void
    {
        $outputs = $this->addressOf('_var_outputs_8c174160');

        $this->call('_CabinetMotorSend_8c024554')->with(0x3f);

        $this->shouldWriteByte($outputs + 1, 0x3f);
        $this->shouldWriteByte($outputs + 2, 1);
    }
};
