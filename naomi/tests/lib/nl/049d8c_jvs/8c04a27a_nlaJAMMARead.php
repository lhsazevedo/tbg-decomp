<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function shouldExchange(int $node, int $len, int $reply): void
    {
        $queued = $this->addressOf('_nlaJAMMAAddCommand') + $node * 0x20;
        $this->shouldCall('_nlaJAMMAKeepCommandHead')->with($node, $len, $queued);
        $this->shouldCall('_nlaJAMMAAcknowledge2')->with(0, $node, $len, $queued)->andReturn($reply);
        $this->shouldWriteLong($this->addressOf('_nlaJAMMAAddCommandBytes') + $node * 4, 0);
    }

    public function test_sends_the_queue_and_reads_the_reply(): void
    {
        $this->setSize('_nlaJAMMAAcknowledge2', 4);
        $this->initUint32($this->addressOf('_nlaJAMMAAddCommandBytes') + 1 * 4, 4);
        $board = $this->addressOf('_nlaJAMMAInfo') + 1 * 0xac;
        $bits = $this->alloc(4);
        $coins = $this->alloc(0x10);

        $this->call('_nlaJAMMARead')->with(1, $bits, $coins);

        $this->shouldExchange(1, 4, 0x1234);
        $this->shouldCall('_nlaJAMMAAcknowledgeCheckSub')->with(1, $board, 0x1234)->andReturn(1);
        $this->shouldCall('_nlaJAMMACheckCoinCount')->with(1, $board, $coins);
        $this->shouldCall('_nlaJAMMACheckServiceButton')->with(1, $board, $bits);
    }

    public function test_a_bad_reply_is_not_read(): void
    {
        $this->setSize('_nlaJAMMAAcknowledge2', 4);
        $this->initUint32($this->addressOf('_nlaJAMMAAddCommandBytes') + 1 * 4, 0);
        $board = $this->addressOf('_nlaJAMMAInfo') + 1 * 0xac;

        $this->call('_nlaJAMMARead')->with(1, $this->alloc(4), $this->alloc(0x10));

        $this->shouldExchange(1, 0, 0);
        $this->shouldCall('_nlaJAMMAAcknowledgeCheckSub')->with(1, $board, 0)->andReturn(0);
    }
};
