<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * GameMain runs NAOMI's I/O first every frame (NAOMI_CHANGE_ARCADE_IO), the
 * credits once sound is up (NAOMI_CHANGE_COIN_CREDITS), and after the tasks
 * steps the motor link unless 023be8's setting is 3 or more
 * (NAOMI_CHANGE_MOTOR_STATUS).
 */
return new class extends TestCase {
    public function test_drive_status_path_without_sound_or_motor(): void
    {
        $this->setup(midiHandle: 0, adxPlaying: 0, soundOk: 0);
        $this->initUint32($this->addressOf('_var_queuesAreInitialized_8c157a60'), 0);
        $this->initUint32($this->addressOf('_init_drvStatPending_8c03bfa8'), 1);
        $this->initUint32($this->addressOf('_var_gdErr_8c18ad14'), 0);

        $this->call('_GameMain_8c01392e');

        $this->shouldRunTheIo(coins: false);
        $this->shouldCall('_gdFsGetSysHn')->andReturn(0xbeba0001);
        $this->shouldCall('_gdFsGetStat')->with(0xbeba0001)->andReturn(0); // GDD_STAT_IDLE
        $this->shouldWriteTo('_init_drvStatPending_8c03bfa8', 0);
        $this->shouldCall('_gdFsGetDrvStat')->andReturn(0); // GDD_DRVSTAT_BUSY
        $this->shouldCall('_gdFsGetDrvStat')->andReturn(0);
        $this->shouldCall('_gdFsReqDrvStat');
        $this->shouldCall('_TaskRunGroup_8c014b42')->with($this->addressOf('_var_tasks_8c1ba3c8'));
        $this->shouldCall('_CabinetGetMotorType_8c0249b2')->andReturn(3);
        $this->shouldReturn(0);
    }

    public function test_sound_up_takes_credits_and_steps_the_motor(): void
    {
        $this->setup(midiHandle: 0xbeba0002, adxPlaying: 1, soundOk: 1);

        $this->call('_GameMain_8c01392e');

        $this->shouldRunTheIo(coins: true);
        $this->shouldCall('_TaskRunGroup_8c014b42')->with($this->addressOf('_var_tasks_8c1ba3c8'));
        $this->shouldCall('_CabinetGetMotorType_8c0249b2')->andReturn(2);
        $this->shouldCall('_CabinetMotorUpdate_8c023d34');
        $this->shouldReturn(0);
    }

    public function test_sound_failed_stops_vibration_and_quits(): void
    {
        $this->setup(midiHandle: 0, adxPlaying: 1, soundOk: 0);
        $this->initUint32($this->addressOf('_var_vibport_8c1ba354'), 0xbebacafe);

        $this->call('_GameMain_8c01392e');

        $this->shouldRunTheIo(coins: false);
        $this->shouldCall('_pdVibMxStop')->with(0xbebacafe);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_sound_failed_without_vibration_quits(): void
    {
        $this->setup(midiHandle: 0, adxPlaying: 1, soundOk: 0);
        $this->initUint32($this->addressOf('_var_vibport_8c1ba354'), -1 & 0xffffffff);

        $this->call('_GameMain_8c01392e');

        $this->shouldRunTheIo(coins: false);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    private function setup(int $midiHandle, int $adxPlaying, int $soundOk): void
    {
        $this->setSize('_var_midiHandles_8c0fcd28', 0x10);
        $this->setSize('_var_tasks_8c1ba3c8', 4);
        $this->setSize('_var_vibport_8c1ba354', 4);
        $this->setSize('_init_adxPlaying_8c03bd80', 4);
        $this->setSize('_var_queuesAreInitialized_8c157a60', 4);

        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28'), $midiHandle);
        $this->initUint32($this->addressOf('_init_adxPlaying_8c03bd80'), $adxPlaying);
        $this->initUint32($this->addressOf('_init_soundOk_8c03bd84'), $soundOk);
    }

    private function shouldRunTheIo(bool $coins): void
    {
        $this->shouldCall('_nlaVblankFunction');
        $this->shouldCall('_CabinetReadSwitches_8c024dd4');
        if ($coins) {
            $this->shouldCall('_CabinetUpdateCredits_8c024ba0');
        }
        $this->shouldCall('_CabinetCheckLink_8c023d52');
        $this->shouldCall('_CabinetSendOutputs_8c0245a0');
        $this->shouldCall('_nlaUpdateSystemBackup');
    }
};
