<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function state(int $state): void
    {
        $this->setSize('_CabinetGetSwitches_8c024c7e', 4);
        $this->initUint32($this->addressOf('_var_menuState_8c1bc7a8') + 0x18, $state);
    }

    public function test_not_before_the_first_logo(): void
    {
        $this->state(1);

        $this->call('_freePlayStart_8c02c668');
    }

    public function test_not_once_started(): void
    {
        $this->state(16);

        $this->call('_freePlayStart_8c02c668');
    }

    public function test_waits_for_start(): void
    {
        $this->state(2);

        $this->call('_freePlayStart_8c02c668');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
    }

    public function test_start_starts_the_game(): void
    {
        $this->state(15);

        $this->call('_freePlayStart_8c02c668');

        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0x80);
        $this->shouldCall('_acceptStart_8c02c290');
    }
};
