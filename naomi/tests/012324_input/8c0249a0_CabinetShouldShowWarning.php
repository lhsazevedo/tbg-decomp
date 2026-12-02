<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_1_while_clear(): void
    {
        $this->initUint32($this->addressOf('_var_settings_8c174164') + 4, 0);

        $this->call('_CabinetShouldShowWarning_8c0249a0');

        $this->shouldReturn(1);
    }

    public function test_0_once_set(): void
    {
        $this->initUint32($this->addressOf('_var_settings_8c174164') + 4, 1);

        $this->call('_CabinetShouldShowWarning_8c0249a0');

        $this->shouldReturn(0);
    }
};
