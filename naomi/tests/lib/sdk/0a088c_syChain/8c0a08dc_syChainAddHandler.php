<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// The first handler of an event Kamui does not own goes in through USER_VECT
// (STC VBR), which sh4objtest does not simulate: only the PVR events' first
// handlers are tested.
return new class extends TestCase {
    private const VBLANK = 0x900;
    private const HBLANK = 0x920;
    private const IML4_AICA = 0xb20;
    private const IN_USE = 0x80000000;

    private function entry(int $i): int
    {
        return $this->addressOf('_sygChainIsrPool') + $i * 16;
    }

    private function key(int $event): int
    {
        return $this->addressOf('_sygChainKeyTbl') + ($event >> 4) * 4;
    }

    /** Entries 1..$used in use, the next one free. */
    private function initPool(int $used): void
    {
        for ($i = 1; $i <= $used; $i++) {
            $this->initUint32($this->entry($i) + 12, self::IN_USE);
        }
        if ($used < 255) {
            $this->initUint32($this->entry($used + 1) + 12, 0);
        }
    }

    private function shouldFill(int $i, int $isr, int $priority, int $arg): void
    {
        $this->shouldWriteLong($this->entry($i), $isr);
        $this->shouldWriteLong($this->entry($i) + 8, $arg);
        $this->shouldWriteLong($this->entry($i) + 12, $priority | self::IN_USE);
    }

    public function test_first_vblank_handler_hooks_kamui(): void
    {
        $this->setSize('_kmSetVSyncCallback', 4);
        $isr = $this->alloc(4);
        $arg = $this->alloc(4);
        $this->initUint32($this->key(self::VBLANK), 0);
        $this->initPool(0);

        $this->call('_syChainAddHandler')->with(self::VBLANK, $isr, 5, $arg);

        $this->shouldCall('_kmSetVSyncCallback')
            ->with($this->addressOf('_syChainMasterHandlerPVR_V'), 0);
        $this->shouldWriteLong($this->key(self::VBLANK), $this->entry(1));
        $this->shouldWriteLong($this->entry(1) + 4, 0);
        $this->shouldFill(1, $isr, 5, $arg);
        $this->shouldReturn(1);
    }

    public function test_first_hblank_handler_hooks_kamui(): void
    {
        $this->setSize('_kmSetHSyncCallback', 4);
        $isr = $this->alloc(4);
        $arg = $this->alloc(4);
        $this->initUint32($this->key(self::HBLANK), 0);
        $this->initPool(2);

        $this->call('_syChainAddHandler')->with(self::HBLANK, $isr, 5, $arg);

        $this->shouldCall('_kmSetHSyncCallback')
            ->with($this->addressOf('_syChainMasterHandlerPVR_H'), 0);
        $this->shouldWriteLong($this->key(self::HBLANK), $this->entry(3));
        $this->shouldWriteLong($this->entry(3) + 4, 0);
        $this->shouldFill(3, $isr, 5, $arg);
        $this->shouldReturn(3);
    }

    public function test_higher_priority_goes_first(): void
    {
        $isr = $this->alloc(4);
        $arg = $this->alloc(4);
        $this->initUint32($this->key(self::IML4_AICA), $this->entry(1));
        $this->initUint32($this->entry(1) + 12, 5 | self::IN_USE);
        $this->initUint32($this->entry(2) + 12, 0);

        $this->call('_syChainAddHandler')->with(self::IML4_AICA, $isr, 3, $arg);

        $this->shouldWriteLong($this->entry(2) + 4, $this->entry(1));
        $this->shouldWriteLong($this->key(self::IML4_AICA), $this->entry(2));
        $this->shouldFill(2, $isr, 3, $arg);
        $this->shouldReturn(2);
    }

    public function test_lower_priority_goes_after(): void
    {
        $isr = $this->alloc(4);
        $arg = $this->alloc(4);
        $this->initUint32($this->key(self::IML4_AICA), $this->entry(1));
        $this->initUint32($this->entry(1) + 4, 0);
        $this->initUint32($this->entry(1) + 12, 1 | self::IN_USE);
        $this->initUint32($this->entry(2) + 12, 0);

        $this->call('_syChainAddHandler')->with(self::IML4_AICA, $isr, 3, $arg);

        $this->shouldWriteLong($this->entry(1) + 4, $this->entry(2));
        $this->shouldWriteLong($this->entry(2) + 4, 0);
        $this->shouldFill(2, $isr, 3, $arg);
        $this->shouldReturn(2);
    }

    public function test_full_pool_refuses(): void
    {
        $this->initUint32($this->key(self::IML4_AICA), 0);
        $this->initPool(255);

        $this->call('_syChainAddHandler')->with(self::IML4_AICA, $this->alloc(4), 3, 0);

        $this->shouldReturn(0);
    }
};
