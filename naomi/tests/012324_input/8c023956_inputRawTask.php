<?php

declare(strict_types=1);

// NAOMI_CHANGE_INPUT_RAW_TASK.

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_copies_port_0s_held_buttons()
    {
        $this->setSize('_var_peripherals_8c1ba35c', 0x34);
        $per = $this->alloc(0x34);
        $this->initUint32($per + 0x08, 0x0606);

        $this->call('_inputRawTask_8c023956')->with($this->alloc(0x20), 0);

        $this->shouldCall('_pdGetPeripheral')->with(0)->andReturn($per);
        $this->shouldWriteLongTo('_var_peripheral_8c1ba358', $per);
        $this->shouldWriteLong($this->addressOf('_var_peripherals_8c1ba35c') + 0x08, 0x0606);
    }
};
