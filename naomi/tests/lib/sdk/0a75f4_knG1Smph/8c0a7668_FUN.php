<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_the_key_it_was_taken_with_frees_the_lock(): void
    {
        $smph = $this->addressOf('_var_8c341f24');
        $this->initUint32($smph + 4, 7);

        $this->call('_FUN_8c0a7668')->with(7);

        $this->shouldWriteLong($smph, 0);
        $this->shouldReturn(0);
    }

    public function test_another_key_fails(): void
    {
        $smph = $this->addressOf('_var_8c341f24');
        $this->initUint32($smph + 4, 7);

        $this->call('_FUN_8c0a7668')->with(6);

        $this->shouldReturn(-1 & 0xffffffff);
    }
};
