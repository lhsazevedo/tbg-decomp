<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ATTRACT_GUIDE.
return new class extends TestCase {
    public function test_clears_the_bus_camera_flag(): void
    {

        $this->call('_AttractClearBusCamera_8c0281ba');

        $this->shouldWriteLongTo('_var_8c1d9094', 0);
    }
};
