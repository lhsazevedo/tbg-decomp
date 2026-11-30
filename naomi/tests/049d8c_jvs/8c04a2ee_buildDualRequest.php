<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function queue(int $node, array $cmds): void
    {
        $this->initUint32($this->addressOf('_var_queuedLen_8c261100') + $node * 4, count($cmds));
        foreach ($cmds as $i => $byte) {
            $this->initUint8($this->addressOf('_var_queued_8c26117c') + $node * 0x20 + $i, $byte);
        }
    }

    public function test_packs_both_boards_queues(): void
    {
        $this->queue(2, [0x30, 0x01]);
        $this->queue(1, []);
        $out = $this->addressOf('_var_dualRequest_8c262104');

        $this->call('_buildDualRequest_8c04a2ee')->with(2, 1);

        $this->shouldCall('_recordSent_8c049e52')->with(2, 2, $this->addressOf('_var_queued_8c26117c') + 2 * 0x20);
        foreach ([2, 2, 0x30, 0x01] as $i => $byte) {
            $this->shouldWriteByte($out + $i, $byte);
        }
        $this->shouldCall('_recordSent_8c049e52')->with(1, 0, $this->addressOf('_var_queued_8c26117c') + 1 * 0x20);
        $this->shouldWriteByte($out + 4, 1);
        $this->shouldWriteByte($out + 5, 0);
        $this->shouldReturn(6);
    }
};
