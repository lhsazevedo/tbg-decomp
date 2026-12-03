<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_counts_an_error(): void
    {
        $count = $this->addressOf('_init_8c1195a8');
        $this->initUint32($count, 6);

        $this->call('_FUN_8c0c2098');

        $this->shouldWriteLong($count, 7);
    }
};
