<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_latched_port(): void
    {
        $this->initUint32($this->addressOf('_kdgGunLatchedPort'), 2);

        $this->call('_kdGetGunLatchedPort');

        $this->shouldReturn(2);
    }
};
