<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_copies_a_record(): void
    {
        $src = $this->alloc(20);
        $dst = $this->alloc(20);
        for ($i = 0; $i < 18; $i++) {
            $this->initUint8($src + $i, 0x40 + $i);
        }

        $this->call('_FUN_8c047b5c')->with($src, $dst);
        for ($i = 0; $i < 18; $i++) {
            $this->shouldWriteByte($dst + $i, 0x40 + $i);
        }
    }
};
