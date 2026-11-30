<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_resums_both_headers(): void
    {
        $data = $this->alloc(8);
        $this->initUint32($this->addressOf('_var_8c2528f0'), $data);
        $this->initUint32($this->addressOf('_var_8c2528f4'), 6);
        $this->initUint32($this->addressOf('_var_8c2528f8'), 8);
        $a = $this->addressOf('_var_8c2528e8');
        $b = $this->addressOf('_var_8c2528ec');

        $this->call('_FUN_8c047d78');
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x5a5a1234);
        foreach ([$a, $b] as $header) {
            $this->shouldWriteWord($header, 0x1234);
            $this->shouldWriteByte($header + 2, 6);
            $this->shouldWriteByte($header + 3, 8);
        }
        $this->shouldCall('_FUN_8c047cee');
        $this->shouldCall('_FUN_8c047d40');
    }
};
