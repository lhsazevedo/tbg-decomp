<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    /* The switch report (0x20) of `node` at offset 3: status, system byte, then each player's bytes. */
    private function report(int $node, int $status, int $players, int $bytes, array $firstBytes): int
    {
        $this->initUint32($this->addressOf('_var_replyOffsets_8c2588dc') + $node * 0x400 + 0x20 * 4, 3);
        $p = $this->addressOf('_var_replies_8c254adc') + $node * 0x200 + 3;
        $this->initUint8($p, $status);
        foreach ($firstBytes as $i => $byte) {
            $this->initUint8($p + 2 + $i * $bytes, $byte);
        }
        $board = $this->alloc(0xac);
        $this->initUint8($board + 0x94, $players);
        $this->initUint8($board + 0x96, $bytes);
        return $board;
    }

    public function test_no_switch_report(): void
    {
        $this->initUint32($this->addressOf('_var_replyOffsets_8c2588dc') + 1 * 0x400 + 0x20 * 4, -1);

        $this->call('_readServiceBits_8c04a188')->with(1, $this->alloc(0xac), $this->alloc(4));
    }

    public function test_a_failed_report(): void
    {
        $board = $this->report(1, 2, 1, 2, [0x40]);

        $this->call('_readServiceBits_8c04a188')->with(1, $board, $this->alloc(4));
    }

    public function test_sets_a_bit_per_service_switch(): void
    {
        $board = $this->report(1, 1, 6, 2, [0x40, 0x80, 0x40, 0x00, 0x40, 0x40]);
        $bits = $this->alloc(4);

        $this->call('_readServiceBits_8c04a188')->with(1, $board, $bits);

        $this->shouldWriteLong($bits, 0);
        $this->shouldWriteLong($bits, 0x10);
        $this->shouldWriteLong($bits, 0x50);
        // players past 4 are not read
    }
};
