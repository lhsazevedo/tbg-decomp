<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_port_s_error(): void
    {
        $this->initUint32($this->addressOf('_pdgPerError') + 5 * 4, 0xff0000fc);

        $this->call('_pdGetPeripheralError')->with(5);

        $this->shouldReturn(0xff0000fc);
    }
};
