<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_resums_both_headers(): void
    {
        $data = $this->alloc(8);
        $this->initUint32($this->addressOf('_var_8c2526ac'), $data);
        $this->initUint32($this->addressOf('_var_8c2526b0'), 6);
        $this->initUint32($this->addressOf('_var_8c2526b4'), 8);
        $a = $this->addressOf('_var_8c25268c');
        $b = $this->addressOf('_var_8c25269c');

        $this->call('_FUN_8c04799c')->with(3, 2);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x5a5a1234);
        foreach ([$a, $b] as $header) {
            $this->shouldWriteLong($header, 0x1234);
            $this->shouldWriteLong($header + 4, 6);
            $this->shouldWriteLong($header + 8, 8);
            $this->shouldWriteLong($header + 12, 0);
        }
        $this->shouldCall('_FUN_8c0478be');
        $this->shouldCall('_FUN_8c047926')->with(3, 2);
    }
};
