<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_clears_and_resums(): void
    {
        $image = $this->addressOf('_var_8c2526e4');
        $a = $this->addressOf('_var_8c2526c0');
        $b = $this->addressOf('_var_8c2526d2');

        $this->call('_FUN_8c047b72');
        for ($i = 0; $i < 36; $i++) {
            $this->shouldWriteByte($image + $i, 0);
        }
        for ($i = 0; $i < 18; $i++) {
            $this->shouldWriteByte($a + $i, 0);
        }
        $this->shouldCall('_FUN_8c0475c4')->with($a + 2, 16)->andReturn(0x1234);
        $this->shouldWriteWord($a, 0x1234);
        $this->shouldCall('_FUN_8c047b5c')->with($a, $b);
    }
};
