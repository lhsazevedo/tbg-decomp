<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_writes_both_copies(): void
    {
        $image = $this->addressOf('_var_8c2526e4');
        $data = $this->alloc(4);
        $this->initUint32($this->addressOf('_var_8c2528f0'), $data);
        $this->initUint32($this->addressOf('_var_8c2528f8'), 4);
        for ($i = 0; $i < 4; $i++) {
            $this->initUint8($data + $i, 0x30 + $i);
        }

        $this->call('_FUN_8c047d40');
        for ($i = 0; $i < 4; $i++) {
            $this->shouldWriteByte($image + 0x2c + $i, 0x30 + $i);
        }
        for ($i = 0; $i < 4; $i++) {
            $this->shouldWriteByte($image + 0x30 + $i, 0x30 + $i);
        }
    }
};
