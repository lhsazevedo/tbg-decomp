<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        foreach (['_FUN_8c04b1e4', '_FUN_8c04b200', '_FUN_8c04b238', '_FUN_8c04b248', '_FUN_8c04b268',
                  '_FUN_8c04b2b4', '_FUN_8c04b2e8', '_FUN_8c04b388', '_FUN_8c04b40c', '_FUN_8c04b462',
                  '_FUN_8c04b4a8', '_FUN_8c04b4ee', '_FUN_8c04b51a', '_FUN_8c04b54a', '_FUN_8c04b54e'] as $fn) {
            $this->setSize($fn, 4);
        }
    }

    private function offset(int $node, int $cmd): int
    {
        return $this->addressOf('_var_replyOffsets_8c2588dc') + $node * 0x400 + $cmd * 4;
    }

    /* A handler that takes `replyBytes` of the reply and one command byte. */
    private function shouldHandle(string $fn, int $replyBytes, int $result): void
    {
        $this->shouldCall($fn)->do(function () use ($replyBytes) {
            $cursor = $this->registers[4]->value;
            $add = function (int $at, int $delta) use ($cursor) {
                $value = ($this->memory->readUInt32($cursor + $at)->value + $delta) & 0xffffffff;
                $this->memory->writeUInt32($cursor + $at, U32::of($value));
            };
            $add(0x00, -$replyBytes);
            $add(0x08, 1);
            $add(0x0c, $replyBytes);
        })->andReturn($result);
    }

    public function test_records_each_commands_report_offset(): void
    {
        $this->resolveSymbols();
        $reply = $this->alloc(0x10);
        $cmds = $this->alloc(4);
        $this->initUint8($cmds + 0, 0x11);
        $this->initUint8($cmds + 1, 0x14);
        $this->initUint8($cmds + 2, 0);

        $this->call('_parseReplies_8c049d8c')->with(2, 3, $reply, $cmds);

        $this->shouldWriteLongTo('_var_replyLen_8c262100', 3);
        $this->shouldWriteLong($this->offset(2, 0x11), -1);
        $this->shouldHandle('_FUN_8c04b2b4', 2, 1);
        $this->shouldWriteLong($this->offset(2, 0x11), 0);
        $this->shouldWriteLong($this->offset(2, 0x14), -1);
        $this->shouldHandle('_FUN_8c04b2e8', 1, 1);
        $this->shouldWriteLong($this->offset(2, 0x14), 2);
        $this->shouldReturn(1);
    }

    public function test_a_failed_handler_counts_a_parse_error(): void
    {
        $this->resolveSymbols();
        $reply = $this->alloc(0x10);
        $cmds = $this->alloc(4);
        $this->initUint8($cmds + 0, 0x20);
        $this->initUint32($this->addressOf('_var_parseErrors_8c2604e0'), 4);

        $this->call('_parseReplies_8c049d8c')->with(1, 3, $reply, $cmds);

        $this->shouldWriteLongTo('_var_replyLen_8c262100', 3);
        $this->shouldWriteLong($this->offset(1, 0x20), -1);
        $this->shouldHandle('_FUN_8c04b388', 1, 2);
        $this->shouldWriteLongTo('_var_parseErrors_8c2604e0', 5);
        $this->shouldReturn(0);
    }

    public function test_no_commands_parses_nothing(): void
    {
        $this->resolveSymbols();
        $cmds = $this->alloc(4);
        $this->initUint8($cmds, 0);

        $this->call('_parseReplies_8c049d8c')->with(1, 3, $this->alloc(4), $cmds);

        $this->shouldReturn(0);
    }
};
