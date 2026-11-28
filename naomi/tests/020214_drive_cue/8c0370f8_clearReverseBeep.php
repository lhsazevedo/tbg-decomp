<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_REVERSE_BEEP
return new class extends TestCase {
    public function test_clears_the_flag(): void
    {
        $state = $this->addressOf('_var_driveCueState_8c2264b8');

        $this->call('_clearReverseBeep_8c0370f8');

        $this->shouldWriteLong($state + 0x1c, 0);
    }
};
