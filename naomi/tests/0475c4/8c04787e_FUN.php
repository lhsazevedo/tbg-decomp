<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_clears_bytes(): void
    {
        $dst = $this->alloc(8);

        $this->call('_FUN_8c04787e')->with(3, $dst);
        $this->shouldWriteByte($dst, 0);
        $this->shouldWriteByte($dst + 1, 0);
        $this->shouldWriteByte($dst + 2, 0);
    }

    public function test_nothing(): void
    {
        $this->call('_FUN_8c04787e')->with(0, $this->alloc(4));
    }
};
