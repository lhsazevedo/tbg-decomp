<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_registers(): void
    {
        $this->call('_FUN_8c0a67ca');

        $this->shouldReturn(0xa05f7000);
    }
};
