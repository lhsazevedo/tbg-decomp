<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_copies_the_settings_out(): void
    {
        $this->setSize('__quick_evn_mvn', 4);
        $result = $this->alloc(8);
        $src = $this->addressOf('_var_settings_8c174164') + 0x16c;

        // SHC passes the return area's address at @(0,R15); r4-r7 are unused.
        $this->call('_CabinetGetOperatorSettings_8c0249be')->with(0, 0, 0, 0, $result);

        $this->shouldCall('__quick_evn_mvn')->do(function () use ($result, $src) {
            if ($this->registers[1]->value !== $result
                || $this->registers[2]->value !== $src
                || $this->registers[0]->value !== 8) {
                throw new \Exception('__quick_evn_mvn: unexpected operands');
            }
        });
    }
};
