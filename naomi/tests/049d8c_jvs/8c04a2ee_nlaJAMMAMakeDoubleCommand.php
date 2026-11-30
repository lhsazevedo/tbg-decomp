<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function queue(int $node, array $cmds): void
    {
        $this->initUint32($this->addressOf('_nlaJAMMAAddCommandBytes') + $node * 4, count($cmds));
        foreach ($cmds as $i => $byte) {
            $this->initUint8($this->addressOf('_nlaJAMMAAddCommand') + $node * 0x20 + $i, $byte);
        }
    }

    public function test_packs_both_boards_queues(): void
    {
        $this->queue(2, [0x30, 0x01]);
        $this->queue(1, []);
        $out = $this->addressOf('_addcmd');

        $this->call('_nlaJAMMAMakeDoubleCommand')->with(2, 1);

        $this->shouldCall('_nlaJAMMAKeepCommandHead')->with(2, 2, $this->addressOf('_nlaJAMMAAddCommand') + 2 * 0x20);
        foreach ([2, 2, 0x30, 0x01] as $i => $byte) {
            $this->shouldWriteByte($out + $i, $byte);
        }
        $this->shouldCall('_nlaJAMMAKeepCommandHead')->with(1, 0, $this->addressOf('_nlaJAMMAAddCommand') + 1 * 0x20);
        $this->shouldWriteByte($out + 4, 1);
        $this->shouldWriteByte($out + 5, 0);
        $this->shouldReturn(6);
    }
};
