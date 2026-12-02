<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function start(int $scene, int $mode): void
    {
        $this->setSize('_SndSetMidiVol_8c0109f4', 4);
        $this->setSize('_SndSetAdxVol_8c010972', 4);
        $system = $this->alloc(8);
        $this->initUint32($system + 4, $mode);
        $this->initUint32($this->addressOf('_var_8c17433c'), $system);
        $volumes = $this->addressOf('_var_settings_8c174164') + 0x28;
        $this->initUint8($volumes, 7);
        $this->initUint8($volumes + 1, 8);
        $this->initUint8($volumes + 2, -3);

        $this->call('_CabinetApplyVolume_8c024294')->with($scene);
    }

    private function shouldRestore(): void
    {
        $this->shouldCall('_SndSetMidiVol_8c0109f4')->with(7);
        $this->shouldCall('_SndSetAdxVol_8c010972')->with(8, 0);
        $this->shouldCall('_SndSetAdxVol_8c010972')->with(-3, 1);
    }

    private function shouldMute(): void
    {
        $this->shouldCall('_SndSetMidiVol_8c0109f4')->with(0);
        $this->shouldCall('_SndSetAdxVol_8c010972')->with(0, 0);
        $this->shouldCall('_SndSetAdxVol_8c010972')->with(0, 1);
    }

    public function test_0_mutes_in_mode_0(): void
    {
        $this->start(0, 0);
        $this->shouldMute();
    }

    public function test_2_mutes_in_mode_0(): void
    {
        $this->start(2, 0);
        $this->shouldMute();
    }

    public function test_0_restores_otherwise(): void
    {
        $this->start(0, 2);
        $this->shouldRestore();
    }

    public function test_1_restores_unless_mode_1(): void
    {
        $this->start(1, 0);
        $this->shouldRestore();
    }

    public function test_1_in_mode_1_keeps_them(): void
    {
        $this->start(1, 1);
    }

    public function test_others_do_nothing(): void
    {
        $this->start(3, 0);
    }
};
