<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// Stops at the first STC VBR, which sh4objtest does not simulate: the
// handler copies to VBR, the cache purges and USER_VECT are untested.
return new class extends TestCase {
    private const CCR = 0xff00001c;
    private const INTSTACK = 0x80000000;

    public function test_int_stack_mode_uses_master_isr_2(): void
    {
        $this->resolveSymbols();
        $stack = $this->alloc(4);
        $this->initUint32(self::CCR, 0x105);

        $this->call('_syIntInit')->with(self::INTSTACK, $stack);

        $this->shouldWriteLong(self::CCR, 0x905);
        $this->shouldWriteLongTo('_syIntExpMastISR', $this->addressOf('_syIntMasterISR_2'));
        $this->shouldWriteLongTo('_syIntMastISR', $this->addressOf('_syIntMasterISR_2'));
        $this->shouldWriteLongTo('_syIntNestCount', 0);
        $this->shouldWriteLongTo('_syIntIntStack', $stack);
        $this->forceStop();
    }

    public function test_local_stack_mode_uses_master_isr(): void
    {
        $this->resolveSymbols();
        $stack = $this->alloc(4);
        $this->initUint32(self::CCR, 0x105);

        $this->call('_syIntInit')->with(0, $stack);

        $this->shouldWriteLong(self::CCR, 0x905);
        $this->shouldWriteLongTo('_syIntExpMastISR', $this->addressOf('_syIntMasterISR'));
        $this->shouldWriteLongTo('_syIntMastISR', $this->addressOf('_syIntMasterISR'));
        $this->shouldWriteLongTo('_syIntNestCount', 0);
        $this->shouldWriteLongTo('_syIntIntStack', 0);
        $this->forceStop();
    }

    private function resolveSymbols(): void
    {
        $this->setSize('_syIntExpMastISR', 4);
        $this->setSize('_syIntMastISR', 4);
        $this->setSize('_syIntNestCount', 4);
        $this->setSize('_syIntIntStack', 4);
        $this->setSize('_syIntMasterISR', 4);
        $this->setSize('_syIntMasterISR_2', 4);
        $this->setSize('_syIntISRRTE', 4);
        $this->setSize('_syIntISRRTE_Bottom', 4);
        $this->setSize('_syIntExpISRTop', 4);
        $this->setSize('_syIntExpISRBottom', 4);
        $this->setSize('_syIntISRTop', 4);
        $this->setSize('_syIntISRBottom', 4);
        $this->setSize('_syIntBrkRteRte', 4);
    }
};
