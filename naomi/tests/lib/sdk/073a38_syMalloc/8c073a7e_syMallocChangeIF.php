<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_null_reverts_to_default(): void
    {
        $prev = $this->alloc(16);
        $this->initUint32($this->addressOf('_sygMallocIFPtr'), $prev);

        $this->call('_syMallocChangeIF')->with(0);

        $this->shouldWriteLongTo('_sygMallocIFPtr', $this->addressOf('_sygMallocIF'));
        $this->shouldReturn($prev);
    }

    public function test_sets_interface(): void
    {
        $prev = $this->alloc(16);
        $mallocIF = $this->alloc(16);
        $this->initUint32($this->addressOf('_sygMallocIFPtr'), $prev);

        $this->call('_syMallocChangeIF')->with($mallocIF);

        $this->shouldWriteLongTo('_sygMallocIFPtr', $mallocIF);
        $this->shouldReturn($prev);
    }
};
