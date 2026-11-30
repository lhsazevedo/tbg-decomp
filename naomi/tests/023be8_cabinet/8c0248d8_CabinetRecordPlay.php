<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    private int $date = 0;

    private function start(int $mode, int $count): int
    {
        $this->setSize('_syRtcGetDate', 4);
        $this->setSize('_syRtcDateToCount', 4);
        $this->setSize('_nlaUpdateUserBackup', 4);
        $this->initUint32($this->addressOf('_var_playStart_8c174354'), 1000);

        $this->call('_CabinetRecordPlay_8c0248d8')->with($mode);

        $this->shouldCall('_syRtcGetDate')->do(function () {
            $this->date = $this->registers[4]->value;
        });
        $this->shouldCall('_syRtcDateToCount')->do(function () use ($count) {
            if ($this->registers[4]->value !== $this->date) {
                throw new \Exception('syRtcDateToCount: not the date read');
            }
            $this->memory->writeUInt32($this->registers[5]->value, U32::of($count));
        });
        return $this->addressOf('_var_settings_8c174164');
    }

    private function seed(int $total, int $min, int $max, int $plays, int $field): void
    {
        $settings = $this->addressOf('_var_settings_8c174164');
        $this->initUint32($settings + 0x08, $plays);
        $this->initUint32($settings + 0x0c, $field);
        $this->initUint32($settings + 0x10, $total);
        $this->initUint32($settings + 0x14, $min);
        $this->initUint32($settings + 0x18, $max);
    }

    public function test_adds_the_runs_time_and_counts_it(): void
    {
        $this->seed(100, 0, 40, 5, 7);
        $settings = $this->start(1, 1050);

        $this->shouldWriteLong($settings + 0x10, 150);
        $this->shouldWriteLong($settings + 0x14, 50);
        $this->shouldWriteLong($settings + 0x18, 50);
        $this->shouldWriteLong($settings + 0x08, 6);
        $this->shouldWriteLong($settings + 0x0c, 8);
        $this->shouldCall('_nlaUpdateUserBackup');
    }

    public function test_a_shorter_run_is_the_minimum(): void
    {
        $this->seed(100, 60, 70, 5, 7);
        $settings = $this->start(0, 1050);

        $this->shouldWriteLong($settings + 0x10, 150);
        $this->shouldWriteLong($settings + 0x14, 50);
        $this->shouldWriteLong($settings + 0x08, 6);
        $this->shouldCall('_nlaUpdateUserBackup');
    }

    public function test_the_totals_saturate(): void
    {
        $this->seed(0xffffffe0, 30, 60, 0xffffffff, 0xffffffff);
        $settings = $this->start(1, 1050);

        $this->shouldWriteLong($settings + 0x10, 0xffffffff);
        $this->shouldWriteLong($settings + 0x08, 0xffffffff);
        $this->shouldWriteLong($settings + 0x0c, 0xffffffff);
        $this->shouldCall('_nlaUpdateUserBackup');
    }
};
