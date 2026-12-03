<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_reads_a_copy(): void
    {
        $image = $this->addressOf('_var_8c2526e4');
        $dst = $this->alloc(4);
        for ($i = 0; $i < 4; $i++) {
            $this->initUint8($image + 0x2c + $i, 0x50 + $i);
        }

        $this->call('_FUN_8c047daa')->with(4, $dst);
        for ($i = 0; $i < 4; $i++) {
            $this->shouldWriteByte($dst + $i, 0x50 + $i);
        }
    }
};
