<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_gun_mode(): void
    {
        $this->call('_pdGunCheck');

        $this->shouldCall('_kdGetDriverMode')->with(8)->andReturn(5);
        $this->shouldReturn(5);
    }
};
