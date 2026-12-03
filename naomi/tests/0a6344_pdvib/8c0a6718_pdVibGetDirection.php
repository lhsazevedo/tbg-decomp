<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_second_expansion_slot_uses_root_connector_1(): void
    {
        // B2: root B0 (6); dirtbl[1 * 4 + 2]
        $this->check(8, 6, 1, 1, 2, 3);
    }

    public function test_other_slots_use_root_connector_0(): void
    {
        // A3: root A0 (0); dirtbl[2 * 4 + 1]
        $this->check(3, 0, 0, 2, 1, 2);
    }

    private function check(int $port, int $rootPort, int $no, int $rootDir, int $extDir, int $dir): void
    {
        $root = $this->alloc(0x78);
        $ext = $this->alloc(0x78);
        $this->initUint8($root + 18 + $no, $rootDir);
        $this->initUint8($ext + 18, $extDir);

        $this->call('_pdVibGetDirection')->with($port);

        $this->shouldCall('_kdGetDeviceInfo')->with($rootPort)->andReturn($root);
        $this->shouldCall('_kdGetDeviceInfo')->with($port)->andReturn($ext);
        $this->shouldReturn($dir);
    }
};
