<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_LATE_DRAIN: set by each late drain.
 */
return new class extends TestCase {
    public function test_sets_the_flag(): void
    {
        $this->call('_setLateBlink_8c042cf4');

        $this->shouldWriteLongTo('_var_lateBlinkOn_8c245028', 1);
    }
};
