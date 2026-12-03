<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_optimize_count(): void
    {
        $this->call('_pdGetOptimize');

        $this->shouldCall('_kdGetDriverMode')->with(0)->andReturn(3);
        $this->shouldReturn(3);
    }
};
