<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_backs_up_the_credits(): void
    {
        $this->call('_nlaUpdateCreditData');
        $this->shouldCall('_FUN_8c04954c');
        $this->shouldCall('_FUN_8c047716');
    }
};
