<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_global_error(): void
    {
        $wk = $this->alloc(0x1080);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);

        $this->call('_gdFsSetGlobalErrG')->with(-9 & 0xffffffff);

        $this->shouldWriteLong($wk + 48, -9 & 0xffffffff);
        $this->shouldReturn(1);
    }
};
