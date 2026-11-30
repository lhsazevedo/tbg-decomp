<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    /* The coin report (0x21) of `node` at offset 5 of its replies: status, then a word per slot. */
    private function report(int $node, int $status, array $slots): int
    {
        $this->initUint32($this->addressOf('_var_replyOffsets_8c2588dc') + $node * 0x400 + 0x21 * 4, 5);
        $p = $this->addressOf('_var_replies_8c254adc') + $node * 0x200 + 5;
        $this->initUint8($p, $status);
        foreach ($slots as $i => $word) {
            $this->initUint8($p + 1 + $i * 2, $word >> 8);
            $this->initUint8($p + 2 + $i * 2, $word & 0xff);
        }
        $board = $this->alloc(0xac);
        $this->initUint8($board + 0x97, count($slots));
        return $board;
    }

    private function slot(string $array, int $node, int $i): int
    {
        return $this->addressOf($array) + $node * 0x10 + $i * 4;
    }

    public function test_no_coin_report(): void
    {
        $this->initUint32($this->addressOf('_var_replyOffsets_8c2588dc') + 2 * 0x400 + 0x21 * 4, -1);

        $this->call('_readCoins_8c04a034')->with(2, $this->alloc(0xac), $this->alloc(0x10));

        $this->shouldReturn(0);
    }

    public function test_a_failed_report(): void
    {
        $board = $this->report(2, 2, [5]);

        $this->call('_readCoins_8c04a034')->with(2, $board, $this->alloc(0x10));

        $this->shouldReturn(0);
    }

    public function test_counts_conditions_and_resets(): void
    {
        $board = $this->report(2, 1, [0x0005, 0x4000, 0x0000, 0x1001, 0x0007]);
        $this->initUint32($board + 0x90, 0x8000);
        $coins = $this->alloc(0x10);
        $this->initUint32($this->slot('_var_coinCounts_8c261d1c', 2, 0), 3);
        $this->initUint32($this->slot('_var_coinCounts_8c261d1c', 2, 3), 0x0ff0);
        $this->initUint32($this->slot('_var_coinResetting_8c261f0c', 2, 3), 0);
        $this->initUint32($this->addressOf('_var_queuedLen_8c261100') + 2 * 4, 2);
        $queued = $this->addressOf('_var_queued_8c26117c') + 2 * 0x20 + 2;

        $this->call('_readCoins_8c04a034')->with(2, $board, $coins);

        // slot 0 counted up from 3
        $this->shouldWriteLong($coins, 2);
        $this->shouldWriteLong($this->slot('_var_coinCounts_8c261d1c', 2, 0), 5);
        // slot 1 reports a condition
        $this->shouldWriteLong($board + 0x90, 0xc000);
        // slot 2 is empty
        $this->shouldWriteLong($this->slot('_var_coinResetting_8c261f0c', 2, 2), 0);
        // slot 3 overflowed: counted, then decremented by its whole count
        $this->shouldWriteLong($coins + 12, 0x11);
        $this->shouldWriteLong($this->slot('_var_coinCounts_8c261d1c', 2, 3), 0);
        foreach ([0x30, 4, 0x10, 0x01] as $i => $byte) {
            $this->shouldWriteByte($queued + $i, $byte);
        }
        $this->shouldWriteLong($this->addressOf('_var_queuedLen_8c261100') + 2 * 4, 6);
        $this->shouldWriteLong($this->slot('_var_coinResetting_8c261f0c', 2, 3), 1);
        // slots past 4 are not read
        $this->shouldReturn(1);
    }

    public function test_a_resetting_slot_is_not_counted_again(): void
    {
        $board = $this->report(1, 1, [0x2000]);
        $this->initUint32($this->slot('_var_coinResetting_8c261f0c', 1, 0), 1);
        $this->initUint32($this->addressOf('_var_queuedLen_8c261100') + 1 * 4, 0);
        $queued = $this->addressOf('_var_queued_8c26117c') + 1 * 0x20;

        $this->call('_readCoins_8c04a034')->with(1, $board, $this->alloc(0x10));

        foreach ([0x30, 1, 0x20, 0x00] as $i => $byte) {
            $this->shouldWriteByte($queued + $i, $byte);
        }
        $this->shouldWriteLong($this->addressOf('_var_queuedLen_8c261100') + 1 * 4, 4);
        $this->shouldWriteLong($this->slot('_var_coinResetting_8c261f0c', 1, 0), 1);
        $this->shouldReturn(1);
    }
};
