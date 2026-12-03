<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_user_backup_area(): void
    {
        $this->call('_nlaCheckUserBackupArea');
        $this->shouldCall('_FUN_8c047a34')->andReturn(0x3ef4);
        $this->shouldReturn(0x3ef4);
    }
};
