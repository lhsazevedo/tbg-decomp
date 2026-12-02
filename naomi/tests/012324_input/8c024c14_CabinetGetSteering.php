<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_centres_the_steering(): void
    {
        $this->initUint8($this->addressOf('_var_settings_8c174164') + 0x1e, 0x80);

        $this->call('_CabinetGetSteering_8c024c14');

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(0x70);
        $this->shouldReturn(-0x10 & 0xffffffff);
    }
};
