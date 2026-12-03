<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// The last handler of an event Kamui does not own hands the event back
// through USER_VECT (STC VBR), which sh4objtest does not simulate: untested.
return new class extends TestCase {
    private const IN_USE = 0x80000000;

    private function entry(int $i): int
    {
        return $this->addressOf('_sygChainIsrPool') + $i * 16;
    }

    private function key(int $i): int
    {
        return $this->addressOf('_sygChainKeyTbl') + $i * 4;
    }

    /** No entry links to another; no chain. */
    private function initEmpty(): void
    {
        for ($i = 1; $i < 256; $i++) {
            $this->initUint32($this->entry($i) + 4, 0);
        }
        for ($i = 1; $i < 0xc0; $i++) {
            $this->initUint32($this->key($i), 0);
        }
    }

    public function test_unlinks_from_the_previous_handler(): void
    {
        $this->initUint32($this->entry(1) + 4, $this->entry(2));
        $this->initUint32($this->entry(1) + 12, self::IN_USE);
        $this->initUint32($this->entry(2) + 4, $this->entry(3));

        $this->call('_syChainDeleteHandler')->with(2);

        $this->shouldWriteLong($this->entry(1) + 4, $this->entry(3));
        $this->shouldWriteLong($this->entry(2) + 12, 0);
    }

    public function test_head_of_a_chain_passes_it_on(): void
    {
        $this->initEmpty();
        $this->initUint32($this->entry(3) + 4, $this->entry(4));
        $this->initUint32($this->key(0xa2), $this->entry(3));

        $this->call('_syChainDeleteHandler')->with(3);

        $this->shouldWriteLong($this->key(0xa2), $this->entry(4));
        $this->shouldWriteLong($this->entry(3) + 12, 0);
    }

    public function test_last_vblank_handler_unhooks_kamui(): void
    {
        $this->setSize('_kmSetVSyncCallback', 4);
        $this->initEmpty();
        $this->initUint32($this->key(0x90), $this->entry(3));

        $this->call('_syChainDeleteHandler')->with(3);

        $this->shouldWriteLong($this->key(0x90), 0);
        $this->shouldWriteLong($this->entry(3) + 12, 0);
        $this->shouldCall('_kmSetVSyncCallback')->with(0, 0);
    }

    public function test_last_hblank_handler_unhooks_kamui(): void
    {
        $this->setSize('_kmSetHSyncCallback', 4);
        $this->initEmpty();
        $this->initUint32($this->key(0x92), $this->entry(3));

        $this->call('_syChainDeleteHandler')->with(3);

        $this->shouldWriteLong($this->key(0x92), 0);
        $this->shouldWriteLong($this->entry(3) + 12, 0);
        $this->shouldCall('_kmSetHSyncCallback')->with(0, 0);
    }

    public function test_unknown_id_does_nothing(): void
    {
        $this->initEmpty();

        $this->call('_syChainDeleteHandler')->with(3);
    }
};
