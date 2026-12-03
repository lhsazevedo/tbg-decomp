<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_work(): void
    {
        $this->call('_FUN_8c0a67c4');

        $this->shouldReturn($this->addressOf('_var_8c341dd4'));
    }
};
