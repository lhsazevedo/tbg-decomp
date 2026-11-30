<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_loads_the_boot_service(): void
    {
        $this->call('_FUN_8c0495b8');
        $this->shouldCall('_nlaLoadBootService');
    }
};
