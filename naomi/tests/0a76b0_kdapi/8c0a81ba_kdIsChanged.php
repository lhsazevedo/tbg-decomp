<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_asks_the_driver(): void
    {
        $this->setSize('_mpdrv_ischanged', 4);

        $this->call('_kdIsChanged')->with(7);

        $this->shouldCall('_mpdrv_ischanged')->with(7)->andReturn(1);
        $this->shouldReturn(1);
    }
};
