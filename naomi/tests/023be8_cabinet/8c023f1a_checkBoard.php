<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function board(int $players, int $switches, int $analogs, int $coins): void
    {
        $this->setSize('_JvsSetPollBoard_8c04a504', 4);
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 1);
        $board = $this->addressOf('_var_boards_8c253608') + 0xac;
        $this->initUint8($board + 0x94, $players);
        $this->initUint8($board + 0x95, $switches);
        $this->initUint8($board + 0x97, $coins);
        $this->initUint8($board + 0x98, $analogs);
    }

    public function test_no_board_is_1(): void
    {
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 0);

        $this->call('_checkBoard_8c023f1a');

        $this->shouldReturn(1);
    }

    public function test_a_board_meeting_the_specs_is_0(): void
    {
        $this->board(2, 12, 3, 1);

        $this->call('_checkBoard_8c023f1a');

        $this->shouldCall('_JvsSetPollBoard_8c04a504')->with(1);
        $this->shouldReturn(0);
    }

    private function shouldFallShort(int $players, int $switches, int $analogs, int $coins): void
    {
        $this->board($players, $switches, $analogs, $coins);

        $this->call('_checkBoard_8c023f1a');

        $this->shouldCall('_JvsSetPollBoard_8c04a504')->with(1);
        $this->shouldReturn(2);
    }

    public function test_one_player_is_2(): void
    {
        $this->shouldFallShort(1, 12, 3, 1);
    }

    public function test_11_switches_is_2(): void
    {
        $this->shouldFallShort(2, 11, 3, 1);
    }

    public function test_2_axes_is_2(): void
    {
        $this->shouldFallShort(2, 12, 2, 1);
    }

    public function test_no_coin_chute_is_2(): void
    {
        $this->shouldFallShort(2, 12, 3, 0);
    }
};
