<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_updates_part_of_the_user_backup(): void
    {
        $this->call('_nlaUpdateUserBackupPart')->with(8, 16);
        $this->shouldCall('_FUN_8c04799c')->with(8, 16);
    }
};
