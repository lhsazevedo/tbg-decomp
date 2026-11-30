<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_flag_and_saves(): void
    {
        $this->setSize('_nlaUpdateUserBackup', 4);

        $this->call('_CabinetMarkWarningShown_8c024996');

        $this->shouldWriteLong($this->addressOf('_var_settings_8c174164') + 4, 1);
        $this->shouldCall('_nlaUpdateUserBackup');
    }
};
