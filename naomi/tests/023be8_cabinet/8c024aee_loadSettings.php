<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        foreach (['_nlaCheckUserBackupArea', '_nlaInitUserBackup', '_nlaUpdateUserBackup', '_nlaGetTestModeCount'] as $fn) {
            $this->setSize($fn, 4);
        }
    }

    private function load(int $result, int $magic): int
    {
        $this->resolveSymbols();
        $settings = $this->addressOf('_var_settings_8c174164');
        $this->initUint32($settings, $magic);

        $this->call('_loadSettings_8c024aee');

        $this->shouldCall('_nlaCheckUserBackupArea');
        $this->shouldCall('_nlaInitUserBackup')->with(0x174, $settings)->andReturn($result);
        return $settings;
    }

    public function test_a_good_backup_is_kept(): void
    {
        $this->load(0, 0x01010102);
        $this->shouldCall('_nlaGetTestModeCount')->andReturn(1);
        $this->shouldCall('_nlaGetTestModeCount')->andReturn(1);
        $this->shouldReturn(1);
    }

    public function test_the_second_check_clears_the_flag(): void
    {
        $settings = $this->load(0, 0x01010102);
        $this->shouldCall('_nlaGetTestModeCount')->andReturn(1);
        $this->shouldCall('_nlaGetTestModeCount')->andReturn(0);
        $this->shouldWriteLong($settings + 4, 0);
        $this->shouldCall('_nlaUpdateUserBackup');
        $this->shouldReturn(1);
    }

    public function test_a_failed_read_defaults(): void
    {
        $settings = $this->load(3, 0x01010102);
        $this->shouldCall('_defaultSettings_8c024a68')->with($settings);
        $this->shouldCall('_nlaUpdateUserBackup');
        $this->shouldReturn(0);
    }

    public function test_a_bad_magic_defaults(): void
    {
        $settings = $this->load(0, 0x01010101);
        $this->shouldCall('_defaultSettings_8c024a68')->with($settings);
        $this->shouldCall('_nlaUpdateUserBackup');
        $this->shouldReturn(0);
    }
};
