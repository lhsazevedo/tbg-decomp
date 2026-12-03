<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_always_ntsc(): void
    {
        $this->call('_syCblCheckBroadcast');
        $this->shouldReturn(0);
    }
};
