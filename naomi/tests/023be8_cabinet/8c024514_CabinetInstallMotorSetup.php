<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_installs_the_setup(): void
    {
        $this->setSize('_var_tasks_8c1ba3c8', 4);
        $this->setSize('_TaskInstall_8c014ae8', 4);
        $this->setSize('_TitleShowCourseSelect_8c02b7ba', 4);
        $this->initUint8($this->addressOf('_var_settings_8c174164') + 0x171, 0);
        $state = $this->alloc(0x0c);
        $this->initUint32(0xfffff0, $state);

        $this->call('_CabinetInstallMotorSetup_8c024514');

        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_motorSetupTask_8c0244f4'),
            0xfffff4,
            0xfffff0,
            0x0c,
        );
        $this->shouldWriteLong($state, 0);
        $this->shouldWriteLong($state + 8, 0);
    }

    public function test_without_a_motor_calls_title_at_once(): void
    {
        $this->setSize('_TitleShowCourseSelect_8c02b7ba', 4);
        $this->initUint8($this->addressOf('_var_settings_8c174164') + 0x171, 3);

        $this->call('_CabinetInstallMotorSetup_8c024514');

        $this->shouldCall('_TitleShowCourseSelect_8c02b7ba');
    }
};
