<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_installs_the_task_and_records_the_play(): void
    {
        foreach (['_var_tasks_8c1ba3c8', '_TaskInstall_8c014ae8', '_CabinetMotorSend_8c024554',
            '_CabinetRecordPlay_8c0248d8'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $state = $this->alloc(0x84);
        $this->initUint32(0xffffe4, $state);

        $this->call('_showRanking_8c0294e4')->with(2, 4, 1);

        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_rankingTask_8c0293dc'),
            0xffffe8,
            0xffffe4,
            0x84,
        );
        $this->shouldCall('_initRanking_8c029448')->with($state, 4, 1);
        $this->shouldCall('_CabinetMotorSend_8c024554')->with(-1);
        $this->shouldCall('_CabinetRecordPlay_8c0248d8')->with(2);
    }
};
