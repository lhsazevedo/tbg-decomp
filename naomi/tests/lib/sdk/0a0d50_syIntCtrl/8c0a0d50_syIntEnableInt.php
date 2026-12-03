<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// Its one effect is on SR, which sh4objtest does not expose.
return new class extends TestCase {
    public function test_returns(): void
    {
        $this->call('_syIntEnableInt')->with(3);
    }
};
