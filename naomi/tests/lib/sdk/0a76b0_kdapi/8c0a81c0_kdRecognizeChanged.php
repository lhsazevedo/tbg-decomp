<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_tells_the_driver(): void
    {
        $this->setSize('_mpdrv_recognize', 4);

        $this->call('_kdRecognizeChanged')->with(7);

        $this->shouldCall('_mpdrv_recognize')->with(7);
    }
};
