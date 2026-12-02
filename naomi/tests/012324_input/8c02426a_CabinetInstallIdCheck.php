<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_installs_the_id_check(): void
    {
        $this->setSize('_var_tasks_8c1ba3c8', 4);
        $this->setSize('_TaskInstall_8c014ae8', 4);
        $state = $this->alloc(0x30);
        $this->initUint32(0xfffff0, $state);

        $this->call('_CabinetInstallIdCheck_8c02426a');

        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_idCheckTask_8c024258'),
            0xfffff4,
            0xfffff0,
            0x30,
        );
        $this->shouldWriteLong($state, 0);
        $this->shouldWriteLong($state + 4, 0);
        $this->shouldWriteLong($state + 8, 0);
    }
};
