<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// Its last write, to Holly's ISTNRM (0xa05f6900), is one sh4objtest does not
// map: the test stops before it.
return new class extends TestCase {
    public function test_counts_the_overrun(): void
    {
        $info = $this->addressOf('_kdgSystemInfo');
        $this->initUint32($this->addressOf('_kdgSurface'), 1);
        $this->initUint32($info + 0x18, 5);
        $this->initUint16($info + 0x36, 2);

        $this->call('_kdVbOverHandler')->with(0);

        $this->shouldWriteLong($info + 0x18, 6);
        $this->shouldWriteWord($info + 0x36, 3);
        $this->forceStop();
    }
};
