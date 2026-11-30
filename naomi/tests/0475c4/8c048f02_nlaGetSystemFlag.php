<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_system_flags(): void
    {
        $this->call('_nlaGetSystemFlag');
        $this->shouldReturn($this->addressOf('_var_8c25290c'));
    }
};
