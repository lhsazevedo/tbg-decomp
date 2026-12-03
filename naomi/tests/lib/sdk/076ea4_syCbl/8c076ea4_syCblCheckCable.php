<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_display_mode_zero_is_rgb(): void
    {
        $this->resolveCable(0, 2);
    }

    public function test_display_mode_nonzero_is_vga(): void
    {
        $this->resolveCable(1, 0);
    }

    private function resolveCable(int $display, int $cable): void
    {
        $flag = $this->alloc(0x14);
        $this->initUint32($flag + 0x0c, $display);

        $this->call('_syCblCheckCable');

        $this->shouldCall('_nlaGetBootFlag');
        $this->shouldCall('_nlaGetSystemFlag')->andReturn($flag);
        $this->shouldReturn($cable);
    }
};
