<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_packs_the_system_flags(): void
    {
        $flag = $this->alloc(20);
        $dst = $this->alloc(8);
        $this->initUint32($flag + 4, 1);
        $this->initUint32($flag + 8, 2);
        foreach ([0xa1, 0xb2, 0xc3, 0xd4] as $i => $byte) {
            $this->initUint8($flag + 16 + $i, $byte);
        }

        $this->call('_FUN_8c048dbe')->with($flag, $dst);
        $this->shouldWriteByte($dst, 0x12);
        $this->shouldWriteByte($dst + 1, 0xa1);
        $this->shouldWriteByte($dst + 2, 0xb2);
        $this->shouldWriteByte($dst + 3, 0xc3);
        $this->shouldWriteByte($dst + 4, 0xd4);
    }
};
