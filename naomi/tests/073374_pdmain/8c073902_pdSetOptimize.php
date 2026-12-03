<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_optimize_count(): void
    {
        $this->call('_pdSetOptimize')->with(3);

        $this->shouldCall('_kdSetDriverMode')->with(0, 3);
    }
};
