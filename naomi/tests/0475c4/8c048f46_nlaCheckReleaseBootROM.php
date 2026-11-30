<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_check(): void
    {
        $this->initUint32($this->addressOf('_var_8c252904'), 1);

        $this->call('_nlaCheckReleaseBootROM');
        $this->shouldReturn(1);
    }
};
