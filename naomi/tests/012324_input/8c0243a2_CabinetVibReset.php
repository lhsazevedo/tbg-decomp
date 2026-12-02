<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_stops_the_player(): void
    {
        $player = $this->addressOf('_var_vibPlayer_8c174340');

        $this->call('_CabinetVibReset_8c0243a2');

        $this->shouldWriteLong($player, 6);
        $this->shouldWriteLong($player + 4, 0);
        $this->shouldWriteLong($player + 8, 0);
        $this->shouldWriteLong($player + 0x0c, 0);
    }
};
