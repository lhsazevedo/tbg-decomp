<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function start(int $test, int $system): void
    {
        foreach (['_SbExitSystem_8c014a24', '_njWaitVSync', '_nlaJumpTestMode'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->setSize('_nlaInput6149', 16);
        $this->initUint8($this->addressOf('_nlaInput6149') + 5, $test);
        $this->initUint8($this->addressOf('_var_systemSwitches_8c173d5e'), $system);
        $bytes = $this->addressOf('_var_switchBytes_8c173d2e');
        $this->initUint8($bytes, 0x0f);
        $this->initUint8($bytes + 1, 0x81);
        $this->initUint8($bytes + 16, 0x00);
        $this->initUint8($bytes + 17, 0x00);
        $switches = $this->addressOf('_var_switches_8c173d4e');
        $this->initUint16($switches, 0x8033);
        $this->initUint16($switches + 8, 0x0001);

        $this->call('_CabinetReadSwitches_8c024dd4');

        $this->shouldCall('_readReplies_8c024ce6');
        $this->shouldWriteWord($switches + 2, 0x8033);
        $this->shouldWriteWord($switches, 0x810f);
        $this->shouldWriteWord($switches + 4, 0x010c);
        $this->shouldWriteWord($switches + 6, 0x0030);
        $this->shouldWriteWord($switches + 10, 0x0001);
        $this->shouldWriteWord($switches + 8, 0x0000);
        $this->shouldWriteWord($switches + 12, 0x0000);
        $this->shouldWriteWord($switches + 14, 0x0001);
    }

    private function shouldLeave(): void
    {
        $this->shouldCall('_SbExitSystem_8c014a24');
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_nlaJumpTestMode');
    }

    public function test_updates_both_players(): void
    {
        $this->start(0x10, 0);
    }

    public function test_the_test_switch_leaves_for_the_test_mode(): void
    {
        $this->start(0x10, 0x80);
        $this->shouldLeave();
    }

    public function test_so_does_the_systems(): void
    {
        $this->start(0, 0);
        $this->shouldLeave();
    }
};
