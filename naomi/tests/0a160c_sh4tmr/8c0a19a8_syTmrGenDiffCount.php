<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_is_syTmrDiffCount(): void
    {
        $this->call('_syTmrGenDiffCount')->with(0x100, 0x350);

        $this->shouldCall('_syTmrDiffCount')->with(0x100, 0x350)->andReturn(0x250);
        $this->shouldReturn(0x250);
    }
};
