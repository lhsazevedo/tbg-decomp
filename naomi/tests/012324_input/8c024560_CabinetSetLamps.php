<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_0_turns_bits_on(): void
    {
        $outputs = $this->addressOf('_var_outputs_8c174160');
        $this->initUint8($outputs, 0x81);

        $this->call('_CabinetSetLamps_8c024560')->with(0x06, 0);

        $this->shouldWriteByte($outputs, 0x87);
    }

    public function test_1_keeps_only_bits(): void
    {
        $outputs = $this->addressOf('_var_outputs_8c174160');
        $this->initUint8($outputs, 0x87);

        $this->call('_CabinetSetLamps_8c024560')->with(0x06, 1);

        $this->shouldWriteByte($outputs, 0x06);
    }

    public function test_others_do_nothing(): void
    {
        $this->call('_CabinetSetLamps_8c024560')->with(0x06, 2);
    }
};
