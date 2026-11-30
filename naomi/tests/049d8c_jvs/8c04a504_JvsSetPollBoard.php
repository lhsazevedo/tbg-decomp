<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_board(): void
    {
        $this->call('_JvsSetPollBoard_8c04a504')->with(3);

        $this->shouldWriteLongTo('_var_pollBoard_8c253604', 3);
    }
};
