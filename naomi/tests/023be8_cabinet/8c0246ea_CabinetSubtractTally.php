<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_subtracts(): void
    {
        $this->initUint32($this->addressOf('_var_tally_8c174350'), 10);

        $this->call('_CabinetSubtractTally_8c0246ea')->with(3);

        $this->shouldWriteLongTo('_var_tally_8c174350', 7);
    }
};
