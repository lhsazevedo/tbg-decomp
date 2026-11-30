<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function queue(int $i, int $file, int $dst): void
    {
        $queue = $this->addressOf('_var_macFiles_8c1742e8');
        $this->initUint32($queue + $i * 4, $file);
        $this->initUint32($queue + 0x28 + $i * 4, $dst);
    }

    public function test_loads_each_queued_file_into_a_new_block(): void
    {
        $this->setSize('_syMalloc', 4);
        $this->setSize('_FUN_8c04826e', 4);
        $dst0 = $this->alloc(4);
        $dst2 = $this->alloc(4);
        $this->queue(0, 0, $dst0);
        // past the table: skipped
        $this->queue(1, 25, $this->alloc(4));
        $this->queue(2, 24 - 1, $dst2);
        $this->queue(3, -1, 0);

        $this->call('_CabinetLoadMacFiles_8c024012');

        $this->shouldCall('_syMalloc')->with(0xc8ec)->andReturn(0x8c400000);
        $this->shouldWriteLong($dst0, 0x8c400000);
        $this->shouldCall('_FUN_8c04826e')->with(0x200000, 0x8c400000, 0xc8ec);
        $this->shouldCall('_syMalloc')->with(0x234)->andReturn(0x8c500000);
        $this->shouldWriteLong($dst2, 0x8c500000);
        $this->shouldCall('_FUN_8c04826e')->with(0x2d103c, 0x8c500000, 0x234);
        $this->shouldCall('_CabinetClearMacFiles_8c0240c8');
    }

    public function test_stops_after_10(): void
    {
        $this->setSize('_syMalloc', 4);
        $this->setSize('_FUN_8c04826e', 4);
        for ($i = 0; $i < 10; $i++) {
            $this->queue($i, 30, 0);
        }

        $this->call('_CabinetLoadMacFiles_8c024012');

        $this->shouldCall('_CabinetClearMacFiles_8c0240c8');
    }
};
