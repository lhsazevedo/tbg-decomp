<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function entry(): int
    {
        $this->setSize('_TaskUninstall_8c014b66', 4);
        $entry = $this->alloc(0xc4);
        $this->initUint32($entry + 0x00, 3);
        return $entry;
    }

    public function test_runs_the_mode(): void
    {
        $entry = $this->entry();

        $this->call('_nameEntryTask_8c02a0cc')->with(0x00c0ffe0, $entry);

        $this->shouldCall('_nameEntryConfirm_8c029d40')->with($entry)->andReturn(0);
    }

    public function test_done_uninstalls(): void
    {
        $entry = $this->entry();

        $this->call('_nameEntryTask_8c02a0cc')->with(0x00c0ffe0, $entry);

        $this->shouldCall('_nameEntryConfirm_8c029d40')->with($entry)->andReturn(1);
        $this->shouldCall('_TaskUninstall_8c014b66')->with(0x00c0ffe0);
    }
};
