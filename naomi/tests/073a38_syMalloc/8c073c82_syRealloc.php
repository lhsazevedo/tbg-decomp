<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_calls_the_interface(): void
    {
        $mallocIF = $this->alloc(16);
        $fn = $this->alloc(4);
        $this->initUint32($this->addressOf('_sygMallocIFPtr'), $mallocIF);
        $this->initUint32($mallocIF + 12, $fn);

        $this->call('_syRealloc')->with(0x8c123420, 100);

        $this->shouldCall($fn)->with(0x8c123420, 100)->andReturn(0x8c123500);
        $this->shouldReturn(0x8c123500);
    }
};
