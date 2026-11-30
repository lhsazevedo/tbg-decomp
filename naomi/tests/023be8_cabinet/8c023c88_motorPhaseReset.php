<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sends_the_reset(): void
    {
        $link = $this->alloc(0x0c);

        $this->call('_motorPhaseReset_8c023c88')->with($link, 0);

        $this->shouldCall('_CabinetMotorSend_8c024554')->with(-0x0f);
        $this->shouldWriteLong($link + 4, 1);
    }
};
