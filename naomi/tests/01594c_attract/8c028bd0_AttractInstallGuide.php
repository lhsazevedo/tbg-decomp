<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

// NAOMI_CHANGE_ATTRACT_GUIDE: the overlay task, with the demo player under it;
// demo 1 gets the tour, demo 0 the guide's textbox.
return new class extends TestCase {
    private function install(int $demo, int $mode): int
    {
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);
        $this->initUint32($this->addressOf('_var_demoIndex_8c1bb8d8'), $demo);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20'), 3);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 4, 5);
        $state = $this->alloc(0x2c);

        $this->call('_AttractInstallGuide_8c028bd0');

        $this->shouldCall('_TaskInstall_8c014ae8')
            ->with(
                $this->addressOf('_var_tasks_8c1ba3c8'),
                $this->addressOf('_guideTask_8c028b30'),
                0xfffff0,
                0xffffec,
                0x2c
            )->do(function ($params) use ($state) {
                $this->memory->writeUInt32($params[3], U32::of($state));
            });
        $this->shouldCall('_memset')->with($state, 0, 0x2c);
        $this->shouldWriteLong($state + 0x00, $mode);
        $this->shouldWriteLong($state + 0x08, 0);
        $this->shouldWriteLong($state + 0x20, 3);
        $this->shouldWriteLong($state + 0x24, 5);
        $this->shouldWriteLongTo('_var_gameStarted_8c1d9128', 0);
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba5e8'),
            $this->addressOf('_ReplayMenuDemoPlayTask_8c016bf4'),
            0xfffff0,
            0xffffec,
            0
        );
        $this->shouldCall('_CabinetInstallIdCheck_8c02426a');
        return $state;
    }

    public function test_guide(): void
    {
        $this->install(0, 1);
        $this->shouldCall('_MessageBoxOpenTextbox_8c02ae3e')->with(95, 432, -4.5, 640, 40, 0, 0, -1);
    }

    public function test_tour(): void
    {
        $this->install(1, 0);
        $this->shouldCall('_CinematicStartTour_8c025af4');
    }
};
