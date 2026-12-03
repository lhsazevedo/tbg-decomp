<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_installs_the_handlers_and_clears_the_state(): void
    {
        $this->setSize('_syChainAddHandler', 4);
        $this->setSize('_memset', 4);
        $chId = $this->addressOf('_kdgChID');

        $this->call('_init_sub');

        $this->shouldCall('_syChainAddHandler')
            ->with(0x0900, $this->addressOf('_kdVbInHandler'), 0x38, 0)->andReturn(11);
        $this->shouldWriteLong($chId, 11);
        $this->shouldCall('_syChainAddHandler')
            ->with(0x0a00, $this->addressOf('_kdDmaEndHandler0'), 0x01, 0)->andReturn(12);
        $this->shouldWriteLong($chId + 4, 12);
        $this->shouldCall('_syChainAddHandler')
            ->with(0x0a00, $this->addressOf('_kdDmaEndHandler1'), 0x40, 0)->andReturn(13);
        $this->shouldWriteLong($chId + 8, 13);
        $this->shouldCall('_syChainAddHandler')
            ->with(0x0a20, $this->addressOf('_kdVbOverHandler'), 0x01, 0)->andReturn(14);
        $this->shouldWriteLong($chId + 12, 14);
        $this->shouldWriteLong($this->addressOf('_kdgErrFunc'), 0);
        $this->shouldWriteLong($this->addressOf('_kdgSurface'), 0);
        $this->shouldWriteLong($this->addressOf('_kdgBorder'), 0);
        $this->shouldWriteLong($this->addressOf('_kdgFlashFlag'), 0);
        $this->shouldWriteLong($this->addressOf('_kdgGunReadPort'), 0);
        $this->shouldWriteLong($this->addressOf('_kdgGunReqPort'), 0);
        $this->shouldWriteLong($this->addressOf('_kdgGunLatchedPort'), -1 & 0xffffffff);
        $this->shouldWriteLong($this->addressOf('_kdgGunFlashCount'), 0);
        $this->shouldWriteLong($this->addressOf('_kdgDmaType'), 0);
        $this->shouldWriteLong($this->addressOf('_kdgSDCKBCount'), 0);
        $this->shouldCall('_memset')->with($this->addressOf('_kdgSystemInfo'), 0, 0x38);
        $this->shouldCall('_memset')->with($this->addressOf('_kdgDevice'), 0, 0x240);
        $this->shouldCall('_memset')->with($this->addressOf('_kdgCbTbl'), 0, 0x240);
        $this->shouldCall('_memset')->with($this->addressOf('_kdgHandler'), 0, 0x80);
    }
};
