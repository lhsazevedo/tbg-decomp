<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_credit_settings(): void
    {
        $this->call('_nlaGetCreditConf');
        $this->shouldReturn($this->addressOf('_var_8c252920'));
    }
};
