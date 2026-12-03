<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_system_info(): void
    {
        $this->call('_kdGetSystemInfo');

        $this->shouldReturn($this->addressOf('_kdgSystemInfo'));
    }
};
