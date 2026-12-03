<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_exits_kaede(): void
    {
        $this->initUint32($this->addressOf('_pdgKaedeInitFlag'), 1);

        $this->call('_pdExitPeripheral');

        $this->shouldCall('_kdExitSystem');
        $this->ports();
    }

    public function test_kaede_not_initialized(): void
    {
        $this->initUint32($this->addressOf('_pdgKaedeInitFlag'), 0);

        $this->call('_pdExitPeripheral');

        $this->ports();
    }

    private function ports(): void
    {
        $per = $this->addressOf('_pdgPeripheral');
        $this->shouldCall('_memset')->with($per, 0, 24 * 52);
        for ($i = 0; $i < 24; $i++) {
            $this->shouldCall('__pd_peripheral_set_null')->with($per + $i * 52);
            $this->shouldWriteLong($this->addressOf('_pdgPerError') + $i * 4, 0);
        }
    }
};
