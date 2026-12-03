<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_forwards_to_kaede(): void
    {
        $x = $this->alloc(4);
        $y = $this->alloc(4);

        $this->call('_pdGunGetPosition')->with($x, $y);

        $this->shouldCall('_kdGetGunPosition')->with($x, $y);
    }
};
