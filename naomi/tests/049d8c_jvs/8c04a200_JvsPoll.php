<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_FUN_8c0490f6', 4);
        $this->setSize('_FUN_8c049326', 4);
    }

    private function shouldSendQueued(int $node, int $len): void
    {
        $queued = $this->addressOf('_var_queued_8c26117c') + $node * 0x20;
        $this->shouldCall('_recordSent_8c049e52')->with($node, $len, $queued);
        $this->shouldCall('_FUN_8c049326')->with(0, $node, $len, $queued);
        $this->shouldWriteLong($this->addressOf('_var_queuedLen_8c261100') + $node * 4, 0);
    }

    public function test_reads_the_last_reply_then_sends_the_queue(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_var_queuedLen_8c261100') + 3 * 4, 4);
        $board = $this->addressOf('_var_boards_8c253608') + 3 * 0xac;
        $bits = $this->alloc(4);
        $coins = $this->alloc(0x10);

        $this->call('_JvsPoll_8c04a200')->with(3, $bits, $coins);

        $this->shouldCall('_FUN_8c0490f6')->with(0)->andReturn(0x1234);
        $this->shouldCall('_acceptReply_8c049eb8')->with(3, $board, 0x1234)->andReturn(1);
        $this->shouldCall('_readCoins_8c04a034')->with(3, $board, $coins);
        $this->shouldCall('_readServiceBits_8c04a188')->with(3, $board, $bits);
        $this->shouldSendQueued(3, 4);
    }

    public function test_a_bad_reply_is_not_read(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_var_queuedLen_8c261100') + 3 * 4, 0);
        $board = $this->addressOf('_var_boards_8c253608') + 3 * 0xac;

        $this->call('_JvsPoll_8c04a200')->with(3, $this->alloc(4), $this->alloc(0x10));

        $this->shouldCall('_FUN_8c0490f6')->with(0)->andReturn(0);
        $this->shouldCall('_acceptReply_8c049eb8')->with(3, $board, 0)->andReturn(0);
        $this->shouldSendQueued(3, 0);
    }
};
