<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function start(int $pattern, int $step, int $frame): int
    {
        // type 1's patterns
        $this->initUint8($this->addressOf('_var_settings_8c174164') + 0x171, 1);
        $player = $this->addressOf('_var_vibPlayer_8c174340');
        $this->initUint32($player, $pattern);
        $this->initUint32($player + 4, $step);
        $this->initUint32($player + 8, $frame);

        $this->call('_CabinetVibStep_8c024332');
        return $player;
    }

    public function test_6_is_none(): void
    {
        $this->start(6, 0, 0);
    }

    public function test_a_steps_first_frame_sends_its_command(): void
    {
        $player = $this->start(4, 2, 0);
        $this->shouldWriteLong($player + 8, 1);
        // pattern 4's third command, 0xab
        $this->shouldCall('_CabinetMotorSend_8c024554')->with(0xab - 0x100);
        $this->shouldWriteLong($player + 0x0c, 1);
    }

    public function test_holds_it_3_frames(): void
    {
        $player = $this->start(4, 2, 2);
        $this->shouldWriteLong($player + 8, 3);
    }

    public function test_then_moves_on(): void
    {
        $player = $this->start(4, 2, 3);
        $this->shouldWriteLong($player + 8, 4);
        $this->shouldWriteLong($player + 4, 3);
        $this->shouldWriteLong($player + 8, 0);
    }

    public function test_the_end_resets_the_player(): void
    {
        // pattern 3 has 6 commands
        $player = $this->start(3, 5, 3);
        $this->shouldWriteLong($player + 8, 4);
        $this->shouldWriteLong($player + 4, 6);
        $this->shouldWriteLong($player + 8, 0);
        $this->shouldCall('_CabinetVibReset_8c0243a2');
    }
};
