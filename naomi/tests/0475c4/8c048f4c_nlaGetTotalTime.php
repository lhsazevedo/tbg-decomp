<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_reads_the_backed_up_time(): void
    {
        $time = $this->alloc(8);
        $this->initUint32($time, 123456);
        $this->initUint32($this->addressOf('_var_8c252684'), $time);

        $this->call('_nlaGetTotalTime');
        $this->shouldReturn(123456);
    }
};
