<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_frees_the_lock_and_resets_the_key(): void
    {
        $smph = $this->addressOf('_var_8c341f24');

        $this->call('_FUN_8c0a75f4');

        $this->shouldWriteLong($smph, 0);
        $this->shouldWriteLong($smph + 4, 0);
    }
};
