<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_illegal_request(): void
    {
        $wk = $this->alloc(0x150);

        $this->call('_FUN_8c0fb420')->with(0x5000, $wk);

        $this->shouldWriteLong($wk + 16, 5);
    }
};
