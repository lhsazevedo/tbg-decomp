<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_0_before_a_wrap(): void
    {
        $this->initUint32($this->addressOf('_var_scrollWrapped_8c244edc'), 0);

        $this->call('_MessageBoxScrollWrapped_8c042554');

        $this->shouldReturn(0);
    }

    public function test_returns_1_after_a_wrap(): void
    {
        $this->initUint32($this->addressOf('_var_scrollWrapped_8c244edc'), 1);

        $this->call('_MessageBoxScrollWrapped_8c042554');

        $this->shouldReturn(1);
    }
};
