<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_copies_the_routine_and_runs_it(): void
    {
        $this->call('_FUN_8c04b1ac');

        $this->shouldCall('_memcpy')->with(0xadfff000, $this->addressOf('_init_8c06fbac'), 0x60c);
        $this->shouldCall($this->addressOf('_syCacheICI_P2_') | 0xa0000000);
        $this->shouldCall(0x8dfff000);
    }
};
