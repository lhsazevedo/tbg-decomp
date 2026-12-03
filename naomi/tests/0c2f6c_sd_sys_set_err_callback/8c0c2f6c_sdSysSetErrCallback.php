<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_stores_the_callback_in_the_work(): void
    {
        $wrk = $this->alloc(0x43c);
        $this->setSize('_sdgWrkPtr', 4);
        $this->initUint32($this->addressOf('_sdgWrkPtr'), $wrk);

        $this->call('_sdSysSetErrCallback')->with(0x8c123456);

        $this->shouldWriteLong($wrk + 0x438, 0x8c123456);
    }
};
