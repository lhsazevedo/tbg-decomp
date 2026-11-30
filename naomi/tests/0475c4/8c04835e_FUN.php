<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_seeds_the_crc(): void
    {
        $crc = $this->alloc(4);

        $this->call('_FUN_8c04835e')->with($crc);
        $this->shouldWriteLong($crc, 0xdebdeb00);
    }
};
