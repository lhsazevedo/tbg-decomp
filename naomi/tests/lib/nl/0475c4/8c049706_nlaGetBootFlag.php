<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function shouldReload(): void
    {
        $this->shouldCall('_FUN_8c048000')->with($this->addressOf('_var_8c25290c'));
        $this->shouldCall('_FUN_8c04800e')->with($this->addressOf('_var_8c252920'));
    }

    public function test_reads_the_boot_flags(): void
    {
        $this->call('_nlaGetBootFlag');
        $this->shouldCall('_FUN_8c048f08');
        $this->shouldCall('_FUN_8c0495b8');
        $this->shouldReload();
    }
};
