<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_checks_the_board_and_loads_the_settings(): void
    {
        foreach (['_FUN_8c0496bc', '_JvsInit_8c04a960', '_CoinInit_8c049b60', '_memset', '_FUN_8c048f02'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);

        $this->call('_CabinetStart_8c024e4c');

        $this->shouldCall('_FUN_8c0496bc');
        $this->shouldCall('_JvsInit_8c04a960');
        $this->shouldCall('_CoinInit_8c049b60');
        $this->shouldCall('_checkBoard_8c023f1a')->andReturn(2);
        $this->shouldCall('_showIoError_8c023d9c')->with(2);
        $this->shouldCall('_readReplies_8c024ce6');
        $this->shouldCall('_memset')->with($this->addressOf('_var_creditInfo_8c1d8d20'), 0, 108);
        $this->shouldCall('_FUN_8c048f02')->andReturn(0x8c123456);
        $this->shouldWriteLongTo('_var_8c17433c', 0x8c123456);
        $this->shouldCall('_loadSettings_8c024aee');
        $this->shouldCall('_resetOutputs_8c0246b0');
        $this->shouldCall('_motorLinkReset_8c023d42');
    }
};
