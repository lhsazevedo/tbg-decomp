<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_size(): void
    {
        $this->call('_FUN_8c0a678c')->with(0x400000);

        $this->shouldWriteLong($this->addressOf('_var_8c113550'), 0x400000);
        $this->shouldReturn(0);
    }
};
