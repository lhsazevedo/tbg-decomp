<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_callback(): void
    {
        $func = $this->alloc(4);

        $this->call('_kdSetGunCallback')->with($func);

        $this->shouldWriteLong($this->addressOf('_kdgGunCallback'), $func);
    }
};
