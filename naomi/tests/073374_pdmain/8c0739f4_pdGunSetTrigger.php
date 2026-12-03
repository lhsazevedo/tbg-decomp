<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_port_a0(): void
    {
        $this->check(0, 0);
    }

    public function test_port_b0(): void
    {
        $this->check(6, 1);
    }

    public function test_port_c0(): void
    {
        $this->check(12, 2);
    }

    public function test_port_d0(): void
    {
        $this->check(18, 3);
    }

    public function test_other_port(): void
    {
        // loaded before the switch
        $this->setSize('_kdSetGunTrigger', 4);

        $this->call('_pdGunSetTrigger')->with(1);
    }

    private function check(int $port, int $trigger): void
    {
        $this->call('_pdGunSetTrigger')->with($port);

        $this->shouldCall('_kdSetGunTrigger')->with($trigger);
    }
};
