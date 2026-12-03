<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_coin_meters(): void
    {
        $this->call('_nlaGetCoinMeterCount');
        $this->shouldReturn($this->addressOf('_var_8c252964') + 0x64);
    }
};
