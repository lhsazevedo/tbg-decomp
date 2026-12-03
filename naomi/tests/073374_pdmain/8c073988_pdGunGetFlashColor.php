<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_flash_color(): void
    {
        $this->call('_pdGunGetFlashColor');

        $this->shouldCall('_kdGetDriverMode')->with(9)->andReturn(0xff8000);
        $this->shouldReturn(0xff8000);
    }
};
