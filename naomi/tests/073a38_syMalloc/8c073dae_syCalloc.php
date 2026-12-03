<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_calls_the_interface(): void
    {
        $mallocIF = $this->alloc(16);
        $fn = $this->alloc(4);
        $this->initUint32($this->addressOf('_sygMallocIFPtr'), $mallocIF);
        $this->initUint32($mallocIF + 8, $fn);

        $this->call('_syCalloc')->with(3, 4);

        $this->shouldCall($fn)->with(3, 4)->andReturn(0x8c123500);
        $this->shouldReturn(0x8c123500);
    }
};
