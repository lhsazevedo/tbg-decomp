<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_nlaJAMMAAcknowledge', 4);
        $this->setSize('_nlaJAMMAAutoCommandHeadRequest', 4);
    }

    private function shouldSendQueued(int $node, int $len): void
    {
        $queued = $this->addressOf('_nlaJAMMAAddCommand') + $node * 0x20;
        $this->shouldCall('_nlaJAMMAKeepCommandHead')->with($node, $len, $queued);
        $this->shouldCall('_nlaJAMMAAutoCommandHeadRequest')->with(0, $node, $len, $queued);
        $this->shouldWriteLong($this->addressOf('_nlaJAMMAAddCommandBytes') + $node * 4, 0);
    }

    public function test_reads_the_last_reply_then_sends_the_queue(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_nlaJAMMAAddCommandBytes') + 3 * 4, 4);
        $board = $this->addressOf('_nlaJAMMAInfo') + 3 * 0xac;
        $bits = $this->alloc(4);
        $coins = $this->alloc(0x10);

        $this->call('_nlaJAMMAReadNoWait')->with(3, $bits, $coins);

        $this->shouldCall('_nlaJAMMAAcknowledge')->with(0)->andReturn(0x1234);
        $this->shouldCall('_nlaJAMMAAcknowledgeCheckSub')->with(3, $board, 0x1234)->andReturn(1);
        $this->shouldCall('_nlaJAMMACheckCoinCount')->with(3, $board, $coins);
        $this->shouldCall('_nlaJAMMACheckServiceButton')->with(3, $board, $bits);
        $this->shouldSendQueued(3, 4);
    }

    public function test_a_bad_reply_is_not_read(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_nlaJAMMAAddCommandBytes') + 3 * 4, 0);
        $board = $this->addressOf('_nlaJAMMAInfo') + 3 * 0xac;

        $this->call('_nlaJAMMAReadNoWait')->with(3, $this->alloc(4), $this->alloc(0x10));

        $this->shouldCall('_nlaJAMMAAcknowledge')->with(0)->andReturn(0);
        $this->shouldCall('_nlaJAMMAAcknowledgeCheckSub')->with(3, $board, 0)->andReturn(0);
        $this->shouldSendQueued(3, 0);
    }
};
