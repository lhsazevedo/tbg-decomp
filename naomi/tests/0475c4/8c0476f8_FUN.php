<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_copies_crc_and_data_but_not_flag(): void
    {
        $src = $this->alloc(0xf8);
        $dst = $this->alloc(0xf8);
        $this->initUint32($src, 0x1234);
        for ($i = 0; $i < 56; $i++) {
            $this->initUint32($src + 8 + $i * 4, 0x100 + $i);
        }

        $this->call('_FUN_8c0476f8')->with($src, $dst);
        for ($i = 0; $i < 56; $i++) {
            $this->shouldWriteLong($dst + 8 + $i * 4, 0x100 + $i);
        }
        $this->shouldWriteLong($dst, 0x1234);
    }
};
