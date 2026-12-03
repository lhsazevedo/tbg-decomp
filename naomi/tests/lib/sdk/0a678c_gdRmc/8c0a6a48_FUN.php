<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_another_handle_fails(): void
    {
        $this->begin(6, 4);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_not_transferring_fails(): void
    {
        $this->begin(7, 3);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_requests_the_transfer(): void
    {
        $wk = $this->begin(7, 4);
        $this->shouldCall('_FUN_8c0c433a')->with(0x5000, $wk)->andReturn(1);
        $this->shouldReturn(1);
    }

    private function begin(int $gdch, int $stat): int
    {
        $wk = $this->alloc(0x150);
        $this->initUint32($wk + 4, $stat);
        $this->initUint32($wk + 120, 7);

        $this->call('_FUN_8c0a6a48')->with($gdch, 0x5000);

        $this->shouldCall('_FUN_8c0a67c4')->andReturn($wk);
        return $wk;
    }
};
