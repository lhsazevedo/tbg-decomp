<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_runs_p2_cache_set_from_p2(): void
    {
        $this->call('_syHwCacheFinish');

        $this->shouldCall($this->addressOf('_p2_cache_set') | 0xa0000000);
    }
};
