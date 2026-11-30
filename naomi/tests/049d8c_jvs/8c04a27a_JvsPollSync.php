<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function shouldExchange(int $node, int $len, int $reply): void
    {
        $queued = $this->addressOf('_var_queued_8c26117c') + $node * 0x20;
        $this->shouldCall('_recordSent_8c049e52')->with($node, $len, $queued);
        $this->shouldCall('_FUN_8c049128')->with(0, $node, $len, $queued)->andReturn($reply);
        $this->shouldWriteLong($this->addressOf('_var_queuedLen_8c261100') + $node * 4, 0);
    }

    public function test_sends_the_queue_and_reads_the_reply(): void
    {
        $this->setSize('_FUN_8c049128', 4);
        $this->initUint32($this->addressOf('_var_queuedLen_8c261100') + 1 * 4, 4);
        $board = $this->addressOf('_var_boards_8c253608') + 1 * 0xac;
        $bits = $this->alloc(4);
        $coins = $this->alloc(0x10);

        $this->call('_JvsPollSync_8c04a27a')->with(1, $bits, $coins);

        $this->shouldExchange(1, 4, 0x1234);
        $this->shouldCall('_acceptReply_8c049eb8')->with(1, $board, 0x1234)->andReturn(1);
        $this->shouldCall('_readCoins_8c04a034')->with(1, $board, $coins);
        $this->shouldCall('_readServiceBits_8c04a188')->with(1, $board, $bits);
    }

    public function test_a_bad_reply_is_not_read(): void
    {
        $this->setSize('_FUN_8c049128', 4);
        $this->initUint32($this->addressOf('_var_queuedLen_8c261100') + 1 * 4, 0);
        $board = $this->addressOf('_var_boards_8c253608') + 1 * 0xac;

        $this->call('_JvsPollSync_8c04a27a')->with(1, $this->alloc(4), $this->alloc(0x10));

        $this->shouldExchange(1, 0, 0);
        $this->shouldCall('_acceptReply_8c049eb8')->with(1, $board, 0)->andReturn(0);
    }
};
