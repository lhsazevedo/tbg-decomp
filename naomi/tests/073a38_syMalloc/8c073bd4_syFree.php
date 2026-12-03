<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_calls_the_interface(): void
    {
        $mallocIF = $this->alloc(16);
        $fn = $this->alloc(4);
        $this->initUint32($this->addressOf('_sygMallocIFPtr'), $mallocIF);
        $this->initUint32($mallocIF + 4, $fn);

        $this->call('_syFree')->with(0x8c123420);

        $this->shouldCall($fn)->with(0x8c123420);
    }
};
