<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function start(int $pattern, int $motorType, int $started, int $current): int
    {
        $this->initUint8($this->addressOf('_var_settings_8c174164') + 0x171, $motorType);
        $player = $this->addressOf('_var_vibPlayer_8c174340');
        $this->initUint32($player, $current);
        $this->initUint32($player + 0x0c, $started);

        $this->call('_CabinetVibStart_8c0242f4')->with($pattern);
        return $player;
    }

    public function test_starts_a_pattern(): void
    {
        $player = $this->start(3, 0, 0, 6);
        $this->shouldCall('_CabinetVibReset_8c0243a2');
        $this->shouldWriteLong($player, 3);
    }

    public function test_a_stronger_one_takes_over_a_started_one(): void
    {
        $player = $this->start(5, 1, 1, 4);
        $this->shouldWriteLong($player, 5);
    }

    public function test_a_weaker_one_does_not(): void
    {
        $this->start(4, 1, 1, 4);
    }

    public function test_only_3_to_6(): void
    {
        $this->start(2, 1, 0, 6);
    }

    public function test_only_3_to_6_above(): void
    {
        $this->start(7, 1, 0, 6);
    }

    public function test_not_without_a_motor(): void
    {
        $this->start(4, 3, 0, 6);
    }
};
