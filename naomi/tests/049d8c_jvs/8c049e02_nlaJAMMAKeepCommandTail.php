<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_records_the_queued_and_poll_commands(): void
    {
        $poll = $this->addressOf('_nlaJAMMAAutoCommand') + 3 * 0x20;
        $this->initUint32($this->addressOf('_nlaJAMMAAutoCommandBytes') + 3 * 4, 2);
        $this->initUint8($poll, 0x20);
        $this->initUint8($poll + 1, 0x21);
        $cmds = $this->alloc(4);
        $this->initUint8($cmds, 0x30);
        $this->initUint8($cmds + 1, 0x01);
        $this->initUint8($cmds + 2, 0x10);
        $sent = $this->addressOf('_nlaJAMMARecentAutoCommand') + 3 * 0x40;

        $this->call('_nlaJAMMAKeepCommandTail')->with(3, 3, $cmds);

        foreach ([0x20, 0x21, 0x30, 0x01, 0x10] as $i => $byte) {
            $this->shouldWriteByte($sent + $i, $byte);
        }
    }
};
