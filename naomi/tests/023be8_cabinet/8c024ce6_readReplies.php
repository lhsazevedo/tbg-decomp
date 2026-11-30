<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function reply(int $node, int $cmd, int $at, array $bytes): void
    {
        $this->initUint32($this->addressOf('_var_replyOffsets_8c2588dc') + $node * 0x400 + $cmd * 4, $at);
        foreach ($bytes as $i => $b) {
            $this->initUint8($this->addressOf('_var_replies_8c254adc') + $node * 0x200 + $at + $i, $b);
        }
    }

    private function board(int $node, int $players, int $bytes, int $analogs): void
    {
        $board = $this->addressOf('_var_boards_8c253608') + $node * 0xac;
        $this->initUint8($board + 0x94, $players);
        $this->initUint8($board + 0x96, $bytes);
        $this->initUint8($board + 0x98, $analogs);
    }

    public function test_reads_board_1s_switches_and_axes(): void
    {
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 2);
        $this->board(1, 2, 2, 2);
        $this->reply(1, 0x20, 0x10, [1, 0x80, 0x11, 0x12, 0x21, 0x22]);
        $this->reply(1, 0x22, 0x30, [1, 0x12, 0x34, 0xab, 0xcd]);

        $this->call('_readReplies_8c024ce6');

        $this->shouldWriteByte($this->addressOf('_var_systemSwitches_8c173d5e'), 0x80);
        $bytes = $this->addressOf('_var_switchBytes_8c173d2e');
        $this->shouldWriteByte($bytes, 0x11);
        $this->shouldWriteByte($bytes + 1, 0x12);
        $this->shouldWriteByte($bytes + 16, 0x21);
        $this->shouldWriteByte($bytes + 17, 0x22);
        $analogs = $this->addressOf('_var_analogs_8c173f60');
        $this->shouldWriteWord($analogs, 0x1234);
        // the low byte is added sign-extended
        $this->shouldWriteWord($analogs + 2, 0xabcd - 0x100);
    }

    public function test_board_0_without_a_board_and_bad_reports_are_skipped(): void
    {
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 0);
        $this->board(0, 1, 1, 1);
        $this->reply(0, 0x20, 0x10, [2]);
        $this->reply(0, 0x22, 0x30, [2]);

        $this->call('_readReplies_8c024ce6');
    }

    public function test_no_axes_no_analog_report(): void
    {
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 1);
        $this->board(1, 1, 1, 0);
        $this->reply(1, 0x20, 0x10, [1, 0x00, 0x42]);

        $this->call('_readReplies_8c024ce6');

        $this->shouldWriteByte($this->addressOf('_var_systemSwitches_8c173d5e'), 0);
        $this->shouldWriteByte($this->addressOf('_var_switchBytes_8c173d2e'), 0x42);
    }
};
