<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_updates_and_writes_the_eeprom(): void
    {
        $this->call('_nlaUpdateUserEEPROM');
        $this->shouldCall('_FUN_8c047d78');
        $this->shouldCall('_FUN_8c047ca0');
    }
};
