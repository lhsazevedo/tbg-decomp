<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_LATE_DRAIN: cleared once the bus is back on time.
 */
return new class extends TestCase {
    public function test_clears_the_flag(): void
    {
        $this->call('_clearLateBlink_8c042d02');

        $this->shouldWriteLongTo('_var_lateBlinkOn_8c245028', 0);
    }
};
