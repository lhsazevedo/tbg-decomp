<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_setting(): void
    {
        $this->initUint8($this->addressOf('_var_settings_8c174164') + 0x170, 15);

        $this->call('_CabinetGetSegmentRefund_8c0249b8');

        $this->shouldReturn(15);
    }
};
