<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_at_p64(): void
    {
        $callback = $this->alloc(4);
        $param = $this->alloc(4);

        $this->call('_syTmrInt1Set')->with(0x1234, $callback, $param);

        $this->shouldCall('_syTmrInt1SetEx')->with(0x1234, $callback, $param, 2)->andReturn(0xffffffff);
        $this->shouldReturn(0xffffffff);
    }
};
