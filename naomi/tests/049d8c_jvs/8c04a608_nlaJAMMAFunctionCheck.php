<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        foreach (['_nlaJAMMARequest', '_nlaJAMMAAcknowledgeRequest', '_nlaJAMMAAcknowledge', '__divls'] as $fn) {
            $this->setSize($fn, 4);
        }
    }

    /* A reply whose first report's data is `data`. */
    private function frame(int $length, array $data): int
    {
        $frame = $this->alloc(0x40);
        $this->initUint8($frame + 0x07, $length);
        foreach ($data as $i => $byte) {
            $this->initUint8($frame + 0x0a + $i, $byte);
        }
        return $frame;
    }

    private function board(int $node): int
    {
        return $this->addressOf('_nlaJAMMAInfo') + $node * 0xac;
    }

    /* Sends the one-byte command `cmd` to `node` and checks its reply. */
    private function shouldAsk(int $node, int $cmd, int $reply, int $ok): void
    {
        $this->shouldCall('_jammaAccessWait');
        $this->shouldCall('_nlaJAMMARequest')->do(function () use ($node, $cmd) {
            if ($this->registers[4]->value !== 0 || $this->registers[5]->value !== $node
                || $this->registers[6]->value !== 1
                || $this->memory->readUInt8($this->registers[7]->value)->value !== $cmd) {
                throw new \Exception("command $cmd");
            }
        });
        $this->shouldCall('_jammaAccessWait');
        $this->shouldCall('_nlaJAMMAAcknowledgeRequest')->with(0);
        $this->shouldCall('_jammaAccessWait');
        $this->shouldCall('_nlaJAMMAAcknowledge')->with(0)->andReturn($reply);
        $this->shouldCall('_nlaJAMMAAcknowledgeCheckSub2')->with($node, $this->board($node), $reply)->andReturn($ok);
    }

    public function test_reads_the_identity_and_builds_the_poll(): void
    {
        $this->resolveSymbols();
        $board = $this->board(2);
        $poll = $this->addressOf('_nlaJAMMAAutoCommand') + 2 * 0x20;
        $features = [
            0x01, 0x02, 0x0d, 0x00,
            0x02, 0x02, 0x00, 0x00,
            0x03, 0x08, 0x00, 0x00,
            0x05, 0x00, 0x00, 0x00,
            0x06, 0x10, 0x10, 0x01,
            0x12, 0x06, 0x00, 0x00,
            0x00,
        ];

        $this->call('_nlaJAMMAFunctionCheck')->with(2);

        $this->shouldAsk(2, 0x10, $this->frame(6, [0x41, 0x42, 0x00]), 1);
        foreach ([0x41, 0x42, 0x00] as $i => $byte) {
            $this->shouldWriteByte($board + 0x04 + $i, $byte);
        }
        $this->shouldAsk(2, 0x11, $this->frame(3, [0x13]), 1);
        $this->shouldWriteByte($board + 0x84, 0x13);
        $this->shouldAsk(2, 0x12, $this->frame(3, [0x30]), 1);
        $this->shouldWriteByte($board + 0x85, 0x30);
        $this->shouldAsk(2, 0x13, $this->frame(3, [0x10]), 1);
        $this->shouldWriteByte($board + 0x86, 0x10);
        $this->shouldAsk(2, 0x14, $this->frame(0x1b, $features), 1);
        for ($i = 0; $i < 0x20; $i++) {
            $this->shouldWriteByte($poll + $i, 0);
        }
        // switches: 2 players, 13 switches in 2 bytes each
        $this->shouldWriteByte($board + 0x94, 2);
        $this->shouldWriteByte($board + 0x95, 13);
        $this->shouldCall('__divls')->with(12, 8)->using(new RiroCallingConvention())->andReturn(1);
        $this->shouldWriteByte($board + 0x96, 2);
        $this->shouldWriteByte($poll + 0, 0x20);
        $this->shouldWriteByte($poll + 1, 2);
        $this->shouldWriteByte($poll + 2, 2);
        // 2 coin slots
        $this->shouldWriteByte($board + 0x97, 2);
        $this->shouldWriteByte($poll + 3, 0x21);
        $this->shouldWriteByte($poll + 4, 2);
        // 8 analog channels
        $this->shouldWriteByte($board + 0x98, 8);
        $this->shouldWriteByte($poll + 5, 0x22);
        $this->shouldWriteByte($poll + 6, 8);
        // keycode
        $this->shouldWriteByte($board + 0x9a, 1);
        $this->shouldWriteByte($poll + 7, 0x24);
        // screen position
        $this->shouldWriteByte($board + 0x9b, 0x10);
        $this->shouldWriteByte($board + 0x9c, 0x10);
        $this->shouldWriteByte($board + 0x9d, 1);
        $this->shouldWriteByte($poll + 8, 0x25);
        $this->shouldWriteByte($poll + 9, 1);
        // outputs
        $this->shouldWriteByte($board + 0xa0, 6);
        $this->shouldWriteLong($this->addressOf('_nlaJAMMAAutoCommandBytes') + 2 * 4, 10);
        $this->shouldReturn(1);
    }

    public function test_no_switches_still_polls_them(): void
    {
        $this->resolveSymbols();
        $board = $this->board(1);
        $poll = $this->addressOf('_nlaJAMMAAutoCommand') + 1 * 0x20;

        $this->call('_nlaJAMMAFunctionCheck')->with(1);

        $this->shouldAsk(1, 0x10, $this->frame(3, []), 1);
        $this->shouldAsk(1, 0x11, $this->frame(3, [0x13]), 1);
        $this->shouldWriteByte($board + 0x84, 0x13);
        $this->shouldAsk(1, 0x12, $this->frame(3, [0x30]), 1);
        $this->shouldWriteByte($board + 0x85, 0x30);
        $this->shouldAsk(1, 0x13, $this->frame(3, [0x10]), 1);
        $this->shouldWriteByte($board + 0x86, 0x10);
        $this->shouldAsk(1, 0x14, $this->frame(0x0b, [0x01, 0x00, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0x00]), 1);
        for ($i = 0; $i < 0x20; $i++) {
            $this->shouldWriteByte($poll + $i, 0);
        }
        $this->shouldWriteByte($board + 0x94, 0);
        $this->shouldWriteByte($board + 0x95, 0);
        $this->shouldWriteByte($board + 0x96, 0);
        $this->shouldWriteByte($poll + 0, 0x20);
        $this->shouldWriteByte($poll + 1, 0);
        $this->shouldWriteByte($poll + 2, 0);
        // backup
        $this->shouldWriteByte($board + 0xa4, 1);
        $this->shouldWriteLong($this->addressOf('_nlaJAMMAAutoCommandBytes') + 1 * 4, 3);
        $this->shouldReturn(1);
    }

    public function test_stops_at_a_bad_reply(): void
    {
        $this->resolveSymbols();

        $this->call('_nlaJAMMAFunctionCheck')->with(2);

        $this->shouldAsk(2, 0x10, 0, 0);
        $this->shouldReturn(0);
    }
};
