<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    public function test_sets_the_global_error_callback(): void
    {
        $wk = $this->alloc(0x1080);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);

        $this->call('_gdFsEntryErrFuncAllG')->with(0x8c301000, 0x8c302000);

        $this->shouldWriteLong($wk + 36, 0x8c301000);
        $this->shouldWriteLong($wk + 40, 0x8c302000);
    }
};
