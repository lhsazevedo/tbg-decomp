<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_max_size(): void
    {
        $this->call('_FUN_8c047a34');
        $this->shouldReturn(0x3ef4);
    }
};
