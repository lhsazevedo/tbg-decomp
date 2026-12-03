<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_field(): void
    {
        $wk = $this->alloc(0x1080);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk + 28, 0x8c301234);

        $this->call('_gdFsGetWorkHnG');

        $this->shouldReturn(0x8c301234);
    }
};
