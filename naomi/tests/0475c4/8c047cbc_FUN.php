<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_copies_both_headers(): void
    {
        $image = $this->addressOf('_var_8c2526e4');
        $a = $this->addressOf('_var_8c2528e8');
        $b = $this->addressOf('_var_8c2528ec');
        for ($i = 0; $i < 4; $i++) {
            $this->initUint8($image + 0x24 + $i, 0x10 + $i);
            $this->initUint8($image + 0x28 + $i, 0x20 + $i);
        }

        $this->call('_FUN_8c047cbc');
        for ($i = 0; $i < 4; $i++) {
            $this->shouldWriteByte($a + $i, 0x10 + $i);
        }
        for ($i = 0; $i < 4; $i++) {
            $this->shouldWriteByte($b + $i, 0x20 + $i);
        }
    }
};
