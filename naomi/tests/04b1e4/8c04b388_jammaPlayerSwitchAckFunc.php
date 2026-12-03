<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/* A JvsCursor over cmds and reply, with 100 reply and 50 command bytes left. */
return new class extends TestCase {
    private int $cursor;
    private int $cmd;
    private int $reply;

    private function given(array $cmds, array $reply): void
    {
        $this->cmd = $this->alloc(0x10);
        $this->reply = $this->alloc(0x10);
        foreach ($cmds as $i => $v) {
            $this->initUint8($this->cmd + $i, $v);
        }
        foreach ($reply as $i => $v) {
            $this->initUint8($this->reply + $i, $v);
        }
        $this->cursor = $this->alloc(0x10);
        $this->initUint32($this->cursor + 0x00, 100);
        $this->initUint32($this->cursor + 0x04, 50);
        $this->initUint32($this->cursor + 0x08, $this->cmd);
        $this->initUint32($this->cursor + 0x0c, $this->reply);
    }

    /* the report byte, then n more */
    private function shouldTakeReport(int $from, int $to): void
    {
        for ($i = $from; $i < $to; $i++) {
            $this->shouldWriteLong($this->cursor + 0x0c, $this->reply + $i + 1);
            $this->shouldWriteLong($this->cursor + 0x00, 100 - $i - 1);
        }
    }

    private function shouldTakeCommand(int $from, int $to): void
    {
        for ($i = $from; $i < $to; $i++) {
            $this->shouldWriteLong($this->cursor + 0x08, $this->cmd + $i + 1);
            $this->shouldWriteLong($this->cursor + 0x04, 50 - $i - 1);
        }
    }

    public function test_takes_the_system_byte_and_each_players(): void
    {
        $this->given([0x20, 2, 2], [1, 0x80, 1, 2, 3, 4]);

        $this->call('_jammaPlayerSwitchAckFunc')->with($this->cursor);

        $this->shouldTakeReport(0, 1);
        $this->shouldTakeCommand(0, 3);
        $this->shouldTakeReport(1, 2);
        foreach ([3, 4, 5, 6] as $at) {
            $this->shouldWriteLong($this->cursor + 0x0c, $this->reply + $at);
        }
        $this->shouldWriteLong($this->cursor + 0x00, 98 - 4);
        $this->shouldReturn(1);
    }

    public function test_a_parameter_error_has_no_switches(): void
    {
        $this->given([0x20, 2, 2], [2]);

        $this->call('_jammaPlayerSwitchAckFunc')->with($this->cursor);

        $this->shouldTakeReport(0, 1);
        $this->shouldTakeCommand(0, 3);
        $this->shouldReturn(2);
    }
};
