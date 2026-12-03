<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_runs_the_events_chain(): void
    {
        $pool = $this->addressOf('_sygChainIsrPool');
        $isr1 = $this->alloc(4);
        $isr2 = $this->alloc(4);
        $this->initUint32($this->addressOf('_sygChainKeyTbl') + 0xa2 * 4, $pool + 16);
        $this->initUint32($pool + 16, $isr1);
        $this->initUint32($pool + 16 + 4, $pool + 32);
        $this->initUint32($pool + 16 + 8, 0x1111);
        $this->initUint32($pool + 32, $isr2);
        $this->initUint32($pool + 32 + 4, 0);
        $this->initUint32($pool + 32 + 8, 0x2222);

        $this->call('_syChainMasterHandler')->with(0xa20);

        $this->shouldCall($isr1)->with(0x1111);
        $this->shouldCall($isr2)->with(0x2222);
    }
};
