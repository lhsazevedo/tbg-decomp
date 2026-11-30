<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_waits_two_vsyncs(): void
    {
        $this->setSize('_njWaitVSync', 4);

        $this->call('_waitTwoVSyncs_8c04a50a');

        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_njWaitVSync');
    }
};
