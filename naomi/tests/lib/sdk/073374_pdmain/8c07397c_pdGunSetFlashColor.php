<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_flash_color(): void
    {
        $this->call('_pdGunSetFlashColor')->with(0xff8000);

        $this->shouldCall('_kdSetDriverMode')->with(9, 0xff8000);
    }
};
