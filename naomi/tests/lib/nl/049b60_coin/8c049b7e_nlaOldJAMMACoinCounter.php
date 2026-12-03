<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_pulses_each_counter(): void
    {
        $this->setSize('_nlaOutput6149PortD', 4);
        $this->setSize('_nlaGetCoinMeterCount', 4);
        $bits = $this->addressOf('_nlaOutput6149PortD');
        $pulses = $this->addressOf('_meterCount');
        $requests = $this->alloc(16);
        // on, last off frame, idle, idle with a request
        foreach ([12, 1, 0, 0] as $i => $v) {
            $this->initUint32($pulses + $i * 4, $v);
        }
        foreach ([5, 9, 0, 1] as $i => $v) {
            $this->initUint32($requests + $i * 4, $v);
        }

        $this->call('_nlaOldJAMMACoinCounter');

        $this->shouldCall('_nlaGetCoinMeterCount')->andReturn($requests);
        $this->shouldWriteByte($bits, 0);
        $this->shouldWriteByte($bits, 1);
        $this->shouldWriteLong($pulses + 0, 11);
        $this->shouldWriteLong($pulses + 4, 0);
        $this->shouldWriteLong($requests + 4, 0);
        $this->shouldWriteLong($pulses + 12, 12);
    }

    public function test_a_pulse_of_7_is_still_on(): void
    {
        $this->setSize('_nlaOutput6149PortD', 4);
        $this->setSize('_nlaGetCoinMeterCount', 4);
        $bits = $this->addressOf('_nlaOutput6149PortD');
        $pulses = $this->addressOf('_meterCount');
        $requests = $this->alloc(16);
        foreach ([0, 7, 0, 0] as $i => $v) {
            $this->initUint32($pulses + $i * 4, $v);
            $this->initUint32($requests + $i * 4, 0);
        }

        $this->call('_nlaOldJAMMACoinCounter');

        $this->shouldCall('_nlaGetCoinMeterCount')->andReturn($requests);
        $this->shouldWriteByte($bits, 0);
        $this->shouldWriteByte($bits, 2);
        $this->shouldWriteLong($pulses + 4, 6);
    }
};
