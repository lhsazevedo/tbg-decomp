<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_runs_the_phase_with_the_boards_status(): void
    {
        $switches = $this->addressOf('_var_switches_8c173d4e');
        // bits 15-12 of player 1's held are the status' bits 0-3 reversed,
        // player 2's its bits 4-7: 0xc5, passed inverted and unmasked
        $this->initUint16($switches, 0xa000);
        $this->initUint16($switches + 8, 0x3000);
        $link = $this->addressOf('_var_motorLink_8c1742d8');
        $this->initUint32($link + 4, 2);

        $this->call('_motorHandshake_8c023ca0');

        $this->shouldCall('_motorPhaseSync_8c023c26')->with($link, 0xffffff3a);
    }
};
