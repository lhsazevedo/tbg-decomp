<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_receives_and_runs_the_handlers(): void
    {
        $info = $this->addressOf('_kdgSystemInfo');
        $handlers = $this->addressOf('_kdgHandler');
        $this->initUint32($this->addressOf('_kdgDmaType'), 0);
        $this->initUint32($info + 0x0c, 7);
        $first = $this->alloc(4);
        $last = $this->alloc(4);
        for ($i = 0; $i < 32; $i++) {
            $this->initUint32($handlers + $i * 4, 0);
        }
        $this->initUint32($handlers, $first);
        $this->initUint32($handlers + 31 * 4, $last);

        $this->call('_kdDmaEndHandler0')->with(0);

        $this->shouldWriteLong($info + 0x0c, 8);
        $this->shouldCall('_kdRecvFrame');
        $this->shouldCall('_kdExecGun');
        $this->shouldCall($first);
        $this->shouldCall($last);
    }

    public function test_sdckb_switch_ends(): void
    {
        $this->initUint32($this->addressOf('_kdgDmaType'), 1);
        $this->initUint32($this->addressOf('_kdgSDCKBCount'), 3);

        $this->call('_kdDmaEndHandler0')->with(0);

        $this->shouldWriteLong($this->addressOf('_kdgDmaType'), 0);
        $this->shouldWriteLong($this->addressOf('_kdgSDCKBCount'), 4);
    }
};
