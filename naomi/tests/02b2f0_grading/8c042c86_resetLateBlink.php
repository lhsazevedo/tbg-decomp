<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_LATE_DRAIN: the late banner's blink state, reset by GradeInstall.
 */
return new class extends TestCase {
    public function test_clears_the_flag_and_starts_the_timer_at_60(): void
    {
        $this->call('_resetLateBlink_8c042c86');

        $this->shouldWriteLongTo('_var_lateBlinkOn_8c245028', 0);
        $this->shouldWriteLongTo('_var_lateBlinkTimer_8c24502c', 60);
    }
};
