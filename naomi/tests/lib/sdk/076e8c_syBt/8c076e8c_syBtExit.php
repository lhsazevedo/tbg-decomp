<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_runs_the_reboot_routine_then_jumps_to_test_mode(): void
    {
        $this->call('_syBtExit');

        $this->shouldCall('_FUN_8c04b1ac');
        $this->shouldCall('_nlaJumpTestMode');
    }
};
