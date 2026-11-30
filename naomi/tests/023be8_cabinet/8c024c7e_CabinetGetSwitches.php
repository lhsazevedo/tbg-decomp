<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function seed(): int
    {
        $switches = $this->addressOf('_var_switches_8c173d4e');
        $this->initUint16($switches, 0x00f0);
        $this->initUint16($switches + 4, 0x000f);
        $this->initUint16($switches + 8, 0x0033);
        $this->initUint16($switches + 12, 0x00cc);
        return $switches;
    }

    public function test_0_is_held(): void
    {
        $this->seed();
        $this->call('_CabinetGetSwitches_8c024c7e')->with(0, 0x18);
        $this->shouldReturn(0x10);
    }

    public function test_1_is_pressed(): void
    {
        $this->seed();
        $this->call('_CabinetGetSwitches_8c024c7e')->with(1, 0x18);
        $this->shouldReturn(0x08);
    }

    public function test_the_high_byte_is_player_2(): void
    {
        $this->seed();
        $this->call('_CabinetGetSwitches_8c024c7e')->with(1, 0x8400);
        $this->shouldReturn(0x84);
    }

    public function test_others_are_0(): void
    {
        $this->seed();
        $this->call('_CabinetGetSwitches_8c024c7e')->with(2, 0x18);
        $this->shouldReturn(0);
    }
};
