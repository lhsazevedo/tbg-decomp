<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $task = 0x00c0ffe0;

    private function select(int $mode): int
    {
        $select = $this->alloc(0x7c);
        $this->initUint32($select + 0x0c, $mode);
        $this->initUint32($select + 0x14, 2);
        return $select;
    }

    public function test_runs_the_mode(): void
    {
        $select = $this->select(2);

        $this->call('_courseSelectTask_8c02b6a4')->with($this->task, $select);

        $this->shouldCall('_courseSelectInput_8c02b5c8')->with($select)->andReturn(0);
    }

    public function test_shows_the_stop_map_once_done(): void
    {
        $this->setSize('_TaskUninstall_8c014b66', 4);
        $select = $this->select(3);

        $this->call('_courseSelectTask_8c02b6a4')->with($this->task, $select);

        $this->shouldCall('_courseSelectFadeOut_8c02b510')->with($select)->andReturn(1);
        $this->shouldCall('_CabinetClearMacFiles_8c0240c8');
        $this->shouldCall('_queueCourseMacFiles_8c02a2da')->with(2);
        $this->shouldCall('_TitleShowStopMap_8c02ad5c')->with(0);
        $this->shouldCall('_freeCourseSheet_8c02adce')->with($select);
        $this->shouldCall('_TaskUninstall_8c014b66')->with($this->task);
    }
};
