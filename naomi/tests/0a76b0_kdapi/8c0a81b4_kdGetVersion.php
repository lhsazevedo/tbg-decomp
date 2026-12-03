<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_asks_the_driver(): void
    {
        $this->setSize('_mpdrv_get_version', 4);
        $major = $this->alloc(4);
        $minor = $this->alloc(4);

        $this->call('_kdGetVersion')->with($major, $minor);

        $this->shouldCall('_mpdrv_get_version')->with($major, $minor);
    }
};
