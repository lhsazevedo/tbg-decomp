<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function shouldCopy(int $axis, int $offset): void
    {
        $this->setSize('__slow_mvn', 4);
        $this->onCall('__slow_mvn', function () {
            $memory = $this->getMemory();
            $memory->writeBytes($this->registers[1]->value,
                $memory->readBytes($this->registers[2]->value, $this->registers[0]->value));
        });

        $settings = $this->addressOf('_var_settings_8c174164');
        $this->initUint32($settings + 0x1c, 0x00017f00);
        $this->initUint32($settings + 0x20, 0x00027f01);
        $this->initUint32($settings + 0x24, 0x00037f02);

        $range = $this->allocStruct(4);
        $this->initUint32($range->address, 0x00007f00 + ($axis + 1) * 0x10000 + $axis);

        $this->call('_CabinetGetAxisRange_8c0249e4')->with($axis);
        $this->shouldCall('__slow_mvn');
        $this->shouldReturn($range);
    }

    public function test_0_steering(): void
    {
        $this->shouldCopy(0, 0x1c);
    }

    public function test_1_accelerator(): void
    {
        $this->shouldCopy(1, 0x20);
    }

    public function test_2_brake(): void
    {
        $this->shouldCopy(2, 0x24);
    }

    public function test_others_copy_nothing(): void
    {
        $this->call('_CabinetGetAxisRange_8c0249e4')->with(3);
    }
};
