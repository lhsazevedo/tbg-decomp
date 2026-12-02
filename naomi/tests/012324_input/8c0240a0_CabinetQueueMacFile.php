<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_queues_a_file(): void
    {
        $queue = $this->addressOf('_var_macFiles_8c1742e8');
        $this->initUint32($queue + 0x50, 3);
        $dst = $this->alloc(4);

        $this->call('_CabinetQueueMacFile_8c0240a0')->with(7, $dst);

        $this->shouldWriteLong($queue + 3 * 4, 7);
        $this->shouldWriteLong($queue + 0x28 + 3 * 4, $dst);
        $this->shouldWriteLong($queue + 0x50, 4);
    }

    public function test_holds_10(): void
    {
        $queue = $this->addressOf('_var_macFiles_8c1742e8');
        $this->initUint32($queue + 0x50, 10);

        $this->call('_CabinetQueueMacFile_8c0240a0')->with(7, $this->alloc(4));
    }
};
