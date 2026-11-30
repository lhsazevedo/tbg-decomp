<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_queues_the_lamps_and_the_motor_command(): void
    {
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 2);
        $len = $this->addressOf('_var_queuedLen_8c261100') + 2 * 4;
        $this->initUint32($len, 3);
        $queued = $this->addressOf('_var_queued_8c26117c') + 2 * 0x20 + 3;
        $outputs = $this->addressOf('_var_outputs_8c174160');
        $this->initUint8($outputs, 0x5a);
        // bit-reversed 0xcb: its top two bits inverted, then the rest shifted up
        $this->initUint8($outputs + 1, 0xd3);

        $this->call('_CabinetSendOutputs_8c0245a0');

        $this->shouldWriteByte($queued, 0x32);
        $this->shouldWriteByte($queued + 2, 0x5a);
        $this->shouldWriteByte($queued + 1, 3);
        $this->shouldWriteByte($queued + 3, 0xfc);
        $this->shouldWriteByte($queued + 4, 0xd3);
        $this->shouldWriteLong($len, 8);
        $this->shouldWriteByte($outputs + 1, 0xf7);
        $this->shouldWriteByte($outputs + 2, 0);
        $this->shouldWriteByte($outputs, 0);
    }
};
