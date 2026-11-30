<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_user_eeprom_area(): void
    {
        $this->call('_nlaCheckUserEEPROMArea');
        $this->shouldCall('_FUN_8c047dda')->andReturn(42);
        $this->shouldReturn(42);
    }
};
