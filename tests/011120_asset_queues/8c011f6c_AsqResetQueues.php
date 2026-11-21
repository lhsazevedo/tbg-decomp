<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_resetQueue()
    {
        $this->shouldCall('_resetDatQueue_8c01116a')->with();
        $this->shouldCall('_resetNjQueue_8c01147a')->with();
        $this->shouldCall('_resetTexlistQueue_8c0117fe')->with();
        $this->shouldCall('_resetPvmQueue_8c011aa8')->with();

        $this->singleCall('_AsqResetQueues_8c011f6c')->run();
    }
};
