<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_no_port(): void
    {
        $this->call('_pdGunEnter')->with(0);
    }

    public function test_enters_gun_mode(): void
    {
        $this->call('_pdGunEnter')->with(5);

        $this->shouldCall('_kdSetDriverMode')->with(8, 5);
        $this->shouldCall('_kdSetDriverMode')->with(9, 0xffffffff);
        $this->shouldWriteLongTo('_pdgGunMode', 5);
    }
};
