<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_setting(): void
    {
        $this->initUint16($this->addressOf('_var_settings_8c174164') + 0x172, 0xfffd);

        $this->call('_CabinetGetLateDrain_8c0249ac');

        $this->shouldReturn(-3 & 0xffffffff);
    }
};
