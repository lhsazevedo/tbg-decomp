<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_always_shown(): void
    {
        $this->call('_rowShown_8c028e00')->with($this->alloc(0x84), 5);

        $this->shouldReturn(1);
    }
};
