<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function frame(int $node, int $error, array $payload, int $status, int $length): int
    {
        $frame = $this->alloc(0x20);
        $this->initUint8($frame + 0x02, $node);
        $this->initUint8($frame + 0x03, $error);
        $this->initUint8($frame + 0x04, count($payload));
        $this->initUint8($frame + 0x07, $length);
        $this->initUint8($frame + 0x08, $status);
        foreach ($payload as $i => $byte) {
            $this->initUint8($frame + 0x09 + $i, $byte);
        }
        return $frame;
    }

    private function shouldFlagBadReply(int $board): void
    {
        $this->shouldWriteLong($board + 0x88, 1);
        $this->shouldWriteLong($board + 0x8c, 1);
        $this->shouldWriteLongTo('_nlaJAMMAErrorAcknowledge', 8);
    }

    private function shouldCopyAndParse(int $node, array $payload, int $length, int $result): void
    {
        $replies = $this->addressOf('_nlaJAMMAInput') + $node * 0x200;
        foreach ($payload as $i => $byte) {
            $this->shouldWriteByte($replies + $i, $byte);
        }
        $this->shouldCall('_nlaJAMMAMakeAcknowledgeIndex')
            ->with($node, $length - 2, $replies, $this->addressOf('_nlaJAMMARecentAutoCommand') + $node * 0x40)
            ->andReturn($result);
    }

    public function test_no_reply(): void
    {
        $board = $this->alloc(0xac);
        $this->initUint32($this->addressOf('_nlaJAMMAErrorAcknowledge'), 7);

        $this->call('_nlaJAMMAAcknowledgeCheckSub')->with(2, $board, 0);

        $this->shouldFlagBadReply($board);
        $this->shouldReturn(0);
    }

    public function test_counts_the_error_and_the_status(): void
    {
        $board = $this->alloc(0xac);
        $this->initUint32($this->addressOf('_nlaJAMMAErrorAcknowledge'), 7);
        $status = $this->addressOf('_nlaJAMMAAcknowError') + 2 * 0x20 + 1 * 4;
        $report = $this->addressOf('_nlaJAMMAStatusError') + 2 * 0x20 + 4 * 4;
        $this->initUint32($status, 4);
        $this->initUint32($report, 9);

        $this->call('_nlaJAMMAAcknowledgeCheckSub')->with(2, $board, $this->frame(2, 1, [1], 4, 3));

        $this->shouldFlagBadReply($board);
        $this->shouldWriteLong($status, 5);
        $this->shouldWriteLong($report, 10);
        $this->shouldReturn(0);
    }

    public function test_another_boards_reply(): void
    {
        $this->call('_nlaJAMMAAcknowledgeCheckSub')->with(2, $this->alloc(0xac), $this->frame(3, 0, [1], 1, 3));

        $this->shouldReturn(0);
    }

    public function test_copies_and_parses_the_payload(): void
    {
        $this->call('_nlaJAMMAAcknowledgeCheckSub')->with(2, $this->alloc(0xac), $this->frame(2, 0, [1, 0x12, 0x34], 1, 5));

        $this->shouldCopyAndParse(2, [1, 0x12, 0x34], 5, 1);
        $this->shouldReturn(1);
    }

    public function test_a_payload_that_does_not_parse(): void
    {
        $board = $this->alloc(0xac);

        $this->call('_nlaJAMMAAcknowledgeCheckSub')->with(2, $board, $this->frame(2, 0, [1, 0x12], 1, 4));

        $this->shouldCopyAndParse(2, [1, 0x12], 4, 0);
        $this->shouldWriteLong($board + 0x8c, 1);
        $this->shouldReturn(0);
    }
};
