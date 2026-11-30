<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_clears_the_settings(): void
    {
        $this->setSize('_FUN_8c0487f8', 4);
        $this->setSize('_memset', 4);

        $this->call('_CabinetInit_8c024e8e');

        $this->shouldCall('_FUN_8c0487f8');
        $this->shouldCall('_memset')->with($this->addressOf('_var_settings_8c174164'), 0, 0x174);
    }
};
