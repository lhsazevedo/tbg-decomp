<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_forwards_to_kaede(): void
    {
        $func = $this->alloc(4);

        $this->call('_pdGunSetCallback')->with($func);

        $this->shouldCall('_kdSetGunCallback')->with($func);
    }
};
