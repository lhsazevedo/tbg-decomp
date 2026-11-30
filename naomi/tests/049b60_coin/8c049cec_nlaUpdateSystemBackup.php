<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(int $disabled, int $coins, int $frame): void
    {
        $this->setSize('_nlaTestMode', 4);
        $this->setSize('_nlaSystemBackupUpdateFlag', 4);
        $this->setSize('_nlaGetROMDMAStatus', 4);
        $this->setSize('_nlaUpdateCreditData', 4);
        $this->setSize('_nlaUpdateTotalTime', 4);
        $this->initUint32($this->addressOf('_nlaTestMode'), $disabled);
        $this->initUint32($this->addressOf('_nlaSystemBackupUpdateFlag'), $coins);
        $this->initUint32($this->addressOf('_vblankTime'), $frame);
    }

    public function test_disabled_does_nothing(): void
    {
        $this->resolveSymbols(1, 3, 15);

        $this->call('_nlaUpdateSystemBackup');
    }

    public function test_saves_new_coins_with_interrupts_masked(): void
    {
        $this->resolveSymbols(0, 3, 0);

        $this->call('_nlaUpdateSystemBackup');

        $this->shouldCall('_nlaGetROMDMAStatus')->andReturn(0);
        $this->shouldCall('_nlaUpdateCreditData');
        $this->shouldWriteLong($this->addressOf('_nlaSystemBackupUpdateFlag'), 0);
        $this->shouldWriteLong($this->addressOf('_vblankTime'), 1);
    }

    public function test_busy_keeps_the_coins(): void
    {
        $this->resolveSymbols(0, 3, 0);

        $this->call('_nlaUpdateSystemBackup');

        $this->shouldCall('_nlaGetROMDMAStatus')->andReturn(1);
        $this->shouldWriteLong($this->addressOf('_vblankTime'), 1);
    }

    public function test_every_16th_frame_updates_the_clock(): void
    {
        $this->resolveSymbols(0, 0, 15);

        $this->call('_nlaUpdateSystemBackup');

        $this->shouldWriteLong($this->addressOf('_vblankTime'), 16);
        $this->shouldCall('_nlaGetROMDMAStatus')->andReturn(0);
        $this->shouldCall('_nlaUpdateTotalTime');
    }

    public function test_busy_retries_the_clock_next_frame(): void
    {
        $this->resolveSymbols(0, 0, 31);

        $this->call('_nlaUpdateSystemBackup');

        $this->shouldWriteLong($this->addressOf('_vblankTime'), 32);
        $this->shouldCall('_nlaGetROMDMAStatus')->andReturn(1);
        $this->shouldWriteLong($this->addressOf('_vblankTime'), 15);
    }
};
