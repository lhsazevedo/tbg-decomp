<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_finishes_lock_store_queue_and_caches(): void
    {
        $this->setSize('_FUN_8c0a76a4', 4);
        $this->setSize('_sySqFinish', 4);

        $this->call('_syHwFinish');

        $this->shouldCall('_FUN_8c0a76a4');
        $this->shouldCall('_sySqFinish');
        $this->shouldCall('_syHwCacheFinish');
    }
};
