<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_board(): void
    {
        $this->call('_nlaJAMMASetPrimaryNode')->with(3);

        $this->shouldWriteLongTo('_nlaJAMMAPrimaryNode', 3);
    }
};
