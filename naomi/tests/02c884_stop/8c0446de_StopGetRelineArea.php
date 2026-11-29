<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_RELINE_BUS: the PathRecord of a reline point, from
 * CurrentCourse.relineBus_0x50 (8-byte slots); 99 is the first stop's area,
 * as StopGetArea gives it.
 */
return new class extends TestCase {
    private function allocTable(int $slots, int $index, int $record): int
    {
        $table = $this->alloc($slots * 8);
        for ($i = 0; $i < $slots; $i++) {
            $this->initUint32($table + $i * 8, 0);
            $this->initUint32($table + $i * 8 + 4, 0);
        }
        $this->initUint32($table + $index * 8, $record);
        return $table;
    }

    private function seed(int $stopRecord, int $relineRecord): int
    {
        $this->setSize('_var_currentCourse_8c1bb868', 0x54);
        $course = $this->addressOf('_var_currentCourse_8c1bb868');
        $this->initUint32($course + 0x08, $this->allocTable(4, 3, $stopRecord)); // lineBus_0x08
        $this->initUint32($course + 0x50, $this->allocTable(6, 5, $relineRecord)); // relineBus_0x50

        $seg = $this->alloc(0x2c);
        $this->initUint16($seg + 2, 3); // stopAreaId_0x02
        return $seg;
    }

    public function test_relinePoint(): void
    {
        $relineRecord = $this->alloc(0x14);
        $seg = $this->seed($this->alloc(0x14), $relineRecord);

        $this->call('_StopGetRelineArea_8c0446de')->with(5);

        $this->shouldCall('_StopGetSegment_8c02cd6a')->with(0)->andReturn($seg);
        $this->shouldReturn($relineRecord);
    }

    public function test_99IsTheFirstStop(): void
    {
        $stopRecord = $this->alloc(0x14);
        $seg = $this->seed($stopRecord, $this->alloc(0x14));

        $this->call('_StopGetRelineArea_8c0446de')->with(99);

        $this->shouldCall('_StopGetSegment_8c02cd6a')->with(0)->andReturn($seg);
        $this->shouldReturn($stopRecord);
    }
};
