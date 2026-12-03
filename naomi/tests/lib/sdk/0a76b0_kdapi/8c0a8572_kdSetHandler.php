<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_last_slot(): void
    {
        $func = $this->alloc(4);

        $this->call('_kdSetHandler')->with(31, $func);

        $this->shouldWriteLong($this->addressOf('_kdgHandler') + 31 * 4, $func);
    }

    public function test_slot_out_of_range(): void
    {
        $func = $this->alloc(4);

        $this->call('_kdSetHandler')->with(32, $func);
    }
};
