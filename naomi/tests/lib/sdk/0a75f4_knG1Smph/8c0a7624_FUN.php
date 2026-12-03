<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_free_lock_is_taken_with_the_next_key(): void
    {
        $smph = $this->addressOf('_var_8c341f24');
        $key = $this->alloc(4);
        $this->initUint32($smph, 0);
        $this->initUint32($smph + 4, 6);

        $this->call('_FUN_8c0a7624')->with($key);

        $this->shouldWriteLong($smph, 1);
        $this->shouldWriteLong($smph + 4, 7);
        $this->shouldWriteLong($key, 7);
        $this->shouldReturn(0);
    }

    public function test_taken_lock_fails(): void
    {
        $smph = $this->addressOf('_var_8c341f24');
        $key = $this->alloc(4);
        $this->initUint32($smph, 1);

        $this->call('_FUN_8c0a7624')->with($key);

        $this->shouldReturn(-1 & 0xffffffff);
    }
};
