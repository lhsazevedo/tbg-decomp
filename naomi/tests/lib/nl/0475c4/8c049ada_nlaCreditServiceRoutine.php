<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_runs_the_credit_service(): void
    {
        $this->call('_nlaCreditServiceRoutine')->with(0x30, 0x8c100000);
        $this->shouldCall('_nlaCreditProcess')->with(
            $this->addressOf('_var_8c252920'),
            $this->addressOf('_var_8c252964'),
            $this->addressOf('_var_8c252a40'),
            0x30,
            0x8c100000,
            $this->addressOf('_var_8c252a58')
        )->andReturn(4);
        $this->shouldReturn(4);
    }
};
