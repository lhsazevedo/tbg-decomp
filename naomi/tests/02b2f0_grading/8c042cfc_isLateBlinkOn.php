<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_LATE_DRAIN: driveMsgDraw blinks the late banner while set.
 */
return new class extends TestCase {
    public function test_returns_the_flag(): void
    {
        $this->initUint32($this->addressOf('_var_lateBlinkOn_8c245028'), 1);

        $this->call('_isLateBlinkOn_8c042cfc');

        $this->shouldReturn(1);
    }

    public function test_returns_zero_when_clear(): void
    {
        $this->initUint32($this->addressOf('_var_lateBlinkOn_8c245028'), 0);

        $this->call('_isLateBlinkOn_8c042cfc');

        $this->shouldReturn(0);
    }
};
