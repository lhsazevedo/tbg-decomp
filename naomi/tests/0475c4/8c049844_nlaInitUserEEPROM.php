<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_inits_the_user_eeprom(): void
    {
        $this->call('_nlaInitUserEEPROM')->with(20, 0x8c100000);
        $this->shouldCall('_FUN_8c047dde')->with(20, 0x8c100000)->andReturn(3);
        $this->shouldReturn(3);
    }
};
