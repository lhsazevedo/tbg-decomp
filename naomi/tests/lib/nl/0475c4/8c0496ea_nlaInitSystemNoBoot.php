<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function shouldReload(): void
    {
        $this->shouldCall('_FUN_8c048000')->with($this->addressOf('_var_8c25290c'));
        $this->shouldCall('_FUN_8c04800e')->with($this->addressOf('_var_8c252920'));
    }

    public function test_inits_without_loading_the_boot_service(): void
    {
        $this->initUint32($this->addressOf('_var_8c25290c'), 2);

        $this->call('_nlaInitSystemNoBoot');
        $this->shouldReload();
        $this->shouldCall('_nlaInitSystemBoot')->with(2, 1);
    }
};
