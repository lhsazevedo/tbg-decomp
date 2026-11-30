<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function frame(int $node, int $error, int $size, int $status): int
    {
        $frame = $this->alloc(0x20);
        $this->initUint8($frame + 0x02, $node);
        $this->initUint8($frame + 0x03, $error);
        $this->initUint8($frame + 0x04, $size);
        $this->initUint8($frame + 0x08, $status);
        return $frame;
    }

    private function shouldFlagBadReply(int $board): void
    {
        $this->shouldWriteLong($board + 0x88, 1);
        $this->shouldWriteLong($board + 0x8c, 1);
        $this->shouldWriteLongTo('_nlaJAMMAErrorAcknowledge', 8);
    }

    public function test_no_reply(): void
    {
        $board = $this->alloc(0xac);
        $this->initUint32($this->addressOf('_nlaJAMMAErrorAcknowledge'), 7);

        $this->call('_nlaJAMMAAcknowledgeCheckSub2')->with(2, $board, 0);

        $this->shouldFlagBadReply($board);
        $this->shouldReturn(0);
    }

    public function test_counts_the_error_and_the_status(): void
    {
        $board = $this->alloc(0xac);
        $this->initUint32($this->addressOf('_nlaJAMMAErrorAcknowledge'), 7);
        $status = $this->addressOf('_nlaJAMMAAcknowError') + 2 * 0x20 + 3 * 4;
        $report = $this->addressOf('_nlaJAMMAStatusError') + 2 * 0x20 + 2 * 4;
        $this->initUint32($status, 4);
        $this->initUint32($report, 9);

        $this->call('_nlaJAMMAAcknowledgeCheckSub2')->with(2, $board, $this->frame(2, 3, 5, 2));

        $this->shouldFlagBadReply($board);
        $this->shouldWriteLong($status, 5);
        $this->shouldWriteLong($report, 10);
        $this->shouldReturn(0);
    }

    public function test_an_empty_reply_is_bad(): void
    {
        $board = $this->alloc(0xac);
        $this->initUint32($this->addressOf('_nlaJAMMAErrorAcknowledge'), 7);

        $this->call('_nlaJAMMAAcknowledgeCheckSub2')->with(2, $board, $this->frame(2, 0, 0, 1));

        $this->shouldFlagBadReply($board);
        $this->shouldReturn(0);
    }

    public function test_another_boards_reply(): void
    {
        $this->call('_nlaJAMMAAcknowledgeCheckSub2')->with(2, $this->alloc(0xac), $this->frame(1, 0, 5, 1));

        $this->shouldReturn(0);
    }

    public function test_good_reply(): void
    {
        $this->call('_nlaJAMMAAcknowledgeCheckSub2')->with(2, $this->alloc(0xac), $this->frame(2, 0, 5, 1));

        $this->shouldReturn(1);
    }
};
