<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_leaves_gun_mode(): void
    {
        $this->call('_pdGunLeave');

        $this->shouldCall('_kdSetDriverMode')->with(8, 0);
        $this->shouldCall('_kdSetDriverMode')->with(9, 0);
        $this->shouldCall('_kdSetHandler')->with(10, 0);
        $this->shouldWriteLongTo('_pdgGunMode', 0);
    }
};
