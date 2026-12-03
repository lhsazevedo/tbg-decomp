<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_auto_server_runs_the_server(): void
    {
        $this->call('_pdExecPeripheralServer');

        $this->shouldCall('_pdExecPeripheralServerUser');
    }

    public function test_no_auto_server(): void
    {
        $this->initUint32($this->addressOf('_pdgAutoServer'), 0);

        $this->call('_pdExecPeripheralServer');
    }
};
