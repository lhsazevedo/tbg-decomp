<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_counts_and_sends_a_frame(): void
    {
        $info = $this->addressOf('_kdgSystemInfo');
        $this->initUint32($info + 0x08, 41);

        $this->call('_kdVbInHandler')->with(0);

        $this->shouldWriteLong($info + 0x08, 42);
        $this->shouldCall('_kdSendFrame');
    }
};
