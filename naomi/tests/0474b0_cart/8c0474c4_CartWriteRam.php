<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * Only the refusal: sh4objtest's memory is one flat buffer, so a write to the
 * ROM port (0xa05f7000) would allocate up to it.
 */
return new class extends TestCase {
    public function test_too_large_writes_nothing(): void
    {
        $this->call('_CartWriteRam_8c0474c4')->with(0x2000000, $this->alloc(4), 0x10001);

        $this->shouldReturn(0);
    }
};
