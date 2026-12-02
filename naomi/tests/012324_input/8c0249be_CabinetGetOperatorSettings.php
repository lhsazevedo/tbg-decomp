<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_copies_the_settings_out(): void
    {
        $this->setSize('__quick_evn_mvn', 4);
        $this->onCall('__quick_evn_mvn', function () {
            $memory = $this->getMemory();
            $memory->writeBytes($this->registers[1]->value,
                $memory->readBytes($this->registers[2]->value, $this->registers[0]->value));
        });

        $operator = $this->addressOf('_var_settings_8c174164') + 0x16c;
        $this->initUint32($operator + 0, 0x04030201);
        $this->initUint32($operator + 4, 0x08070605);

        $settings = $this->allocStruct(8);
        $this->initUint32($settings->address + 0, 0x04030201);
        $this->initUint32($settings->address + 4, 0x08070605);

        $this->call('_CabinetGetOperatorSettings_8c0249be')->with();
        $this->shouldCall('__quick_evn_mvn');
        $this->shouldReturn($settings);
    }
};
