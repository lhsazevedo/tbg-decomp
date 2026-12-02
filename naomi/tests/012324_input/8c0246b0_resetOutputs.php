<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_clears_the_outputs(): void
    {
        $outputs = $this->addressOf('_var_outputs_8c174160');

        $this->call('_resetOutputs_8c0246b0');

        $this->shouldWriteByte($outputs, 0);
        $this->shouldWriteByte($outputs + 1, 0xff);
        $this->shouldWriteByte($outputs + 2, 0);
        $this->shouldWriteByte($outputs + 3, 0);
    }
};
