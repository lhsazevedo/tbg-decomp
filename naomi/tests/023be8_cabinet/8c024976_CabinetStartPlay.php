<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_starts_the_runs_clock_and_tally(): void
    {
        $this->setSize('_syRtcGetDate', 4);
        $this->setSize('_syRtcDateToCount', 4);
        $date = 0xffffec;

        $this->call('_CabinetStartPlay_8c024976');

        $this->shouldCall('_syRtcGetDate')->with($date);
        $this->shouldCall('_syRtcDateToCount')->with($date, $this->addressOf('_var_playStart_8c174354'));
        $this->shouldWriteLongTo('_var_tally_8c174350', 0);
    }
};
