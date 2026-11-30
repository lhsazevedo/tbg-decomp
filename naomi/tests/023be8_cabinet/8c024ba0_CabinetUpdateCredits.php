<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function start(int $freePlay, int $system, int $credits): void
    {
        foreach (['_nlaGetCreditData', '_sdMidiSetVol', '_sdMidiPlay'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);
        $this->setSize('_var_midiHandles_8c0fcd28', 0x20);
        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28'), 0x8c300000);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 0x40, $freePlay);
        $this->initUint8($this->addressOf('_var_systemSwitches_8c173d5e'), $system);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20'), $credits);

        $this->call('_CabinetUpdateCredits_8c024ba0');

        $this->shouldCall('_nlaGetCreditData')->with($this->addressOf('_var_creditInfo_8c1d8d20'));
    }

    private function shouldChime(): void
    {
        $this->shouldCall('_sdMidiSetVol')->with(0x8c300000, 0, 0);
        $this->shouldCall('_sdMidiPlay')->with(0x8c300000, 1, 24, 0);
    }

    public function test_chimes_on_a_coin(): void
    {
        $this->start(0, 0, 10);
        $this->shouldCall('_coinInserted_8c024b44')->andReturn(1);
        $this->shouldChime();
    }

    public function test_and_on_a_service_credit_up_to_9(): void
    {
        $this->start(0, 0x40, 9);
        $this->shouldCall('_coinInserted_8c024b44')->andReturn(0);
        $this->shouldChime();
    }

    public function test_not_past_9(): void
    {
        $this->start(0, 0x40, 10);
        $this->shouldCall('_coinInserted_8c024b44')->andReturn(0);
    }

    public function test_not_in_free_play(): void
    {
        $this->start(1, 0x40, 0);
    }
};
