<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_a_table(): void
    {
        $this->call('_CabinetGetRanking_8c0249d0')->with(1);

        $this->shouldReturn($this->addressOf('_var_settings_8c174164') + 0x2c + 0xa0);
    }
};
