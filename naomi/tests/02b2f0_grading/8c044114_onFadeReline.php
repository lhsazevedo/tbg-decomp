<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_RELINE_BUS: the fade-complete callback of an off-course run
 * tears the drive down and re-enters it at the reline point.
 */
return new class extends TestCase {
    public function test_reenters_the_drive(): void
    {
        $this->setSize('_var_tasks_8c1bb448', 4);
        $this->setSize('_var_tasks_8c1bac28', 4);
        $this->setSize('_var_tasks_8c1ba5e8', 4);
        $this->setSize('_var_tasks_8c1ba3c8', 4);

        $this->call('_onFadeReline_8c044114');

        $this->shouldCall('_BusCameraSaveState_8c024b4c');
        $this->shouldCall('_saveReline_8c044058');
        $this->shouldCall('_PedestriansUninstallGroups_8c0297da');
        $this->shouldCall('_SignalFree_8c0288be');
        $this->shouldCall('_TaskUninstallGroup_8c014ab4')->with($this->addressOf('_var_tasks_8c1bb448'));
        $this->shouldCall('_TaskUninstallGroup_8c014ab4')->with($this->addressOf('_var_tasks_8c1bac28'));
        $this->shouldCall('_TaskUninstallGroup_8c014ab4')->with($this->addressOf('_var_tasks_8c1ba5e8'));
        $this->shouldCall('_TaskUninstallGroup_8c014ab4')->with($this->addressOf('_var_tasks_8c1ba3c8'));
        $this->shouldCall('_GameEnterDrive_8c01306e');
    }
};
