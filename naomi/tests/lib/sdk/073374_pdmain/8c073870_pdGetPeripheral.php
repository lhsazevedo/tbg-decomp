<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_port_s_peripheral(): void
    {
        $this->call('_pdGetPeripheral')->with(7);

        $this->shouldReturn($this->addressOf('_pdgPeripheral') + 7 * 52);
    }
};
