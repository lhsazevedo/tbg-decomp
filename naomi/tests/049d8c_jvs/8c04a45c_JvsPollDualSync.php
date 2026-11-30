<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_FUN_8c0490f6', 4);
        $this->setSize('_FUN_8c0491e6', 4);
    }

    private function board(int $node): int
    {
        return $this->addressOf('_var_boards_8c253608') + $node * 0xac;
    }

    private function shouldReadBoard(int $node, int $reply, int $bits, int $coins): void
    {
        $this->shouldCall('_acceptReply_8c049eb8')->with($node, $this->board($node), $reply)->andReturn(1);
        $this->shouldCall('_readCoins_8c04a034')->with($node, $this->board($node), $coins);
        $this->shouldCall('_readServiceBits_8c04a188')->with($node, $this->board($node), $bits);
    }

    private function shouldExchange(int $reply): void
    {
        $this->shouldCall('_buildDualRequest_8c04a2ee')->with(2, 1)->andReturn(6);
        $this->shouldCall('_FUN_8c0491e6')->with(0, 2, 6, $this->addressOf('_var_dualRequest_8c262104'))->andReturn($reply);
        $this->shouldWriteLong($this->addressOf('_var_queuedLen_8c261100') + 2 * 4, 0);
        $this->shouldWriteLong($this->addressOf('_var_queuedLen_8c261100') + 1 * 4, 0);
    }

    private function shouldSend(): void
    {
    }

    public function test_reads_both_boards_replies(): void
    {
        $this->resolveSymbols();
        $reply = $this->alloc(0x40);
        $this->initUint8($reply + 4, 0x10);
        $bits = $this->alloc(4);
        $coins = $this->alloc(0x10);
        $bits2 = $this->alloc(4);
        $coins2 = $this->alloc(0x10);

        $this->call('_JvsPollDualSync_8c04a45c')->with(2, $bits, $coins, 1, $bits2, $coins2);

        $this->shouldExchange($reply);
        $this->shouldReadBoard(2, $reply, $bits, $coins);
        // the second board's frame follows the first
        $this->shouldReadBoard(1, $reply + 0x13, $bits2, $coins2);
        $this->shouldSend();
    }

    public function test_a_bad_first_reply_skips_both(): void
    {
        $this->resolveSymbols();

        $this->call('_JvsPollDualSync_8c04a45c')->with(2, $this->alloc(4), $this->alloc(0x10), 1, $this->alloc(4), $this->alloc(0x10));

        $this->shouldExchange(0);
        $this->shouldCall('_acceptReply_8c049eb8')->with(2, $this->board(2), 0)->andReturn(0);
        $this->shouldSend();
    }
};
