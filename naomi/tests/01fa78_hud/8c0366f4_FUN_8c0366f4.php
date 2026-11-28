<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_SEGMENT_START_CARDS: the second segment of a day or night
// course starts behind card 13, its clock 450 frames before the segment's
// time in the course config's table.
return new class extends TestCase {
    private int $config;

    private function setup(int $segment, int $timeOfDay): void
    {
        $this->setSize('_var_currentSegment_8c228708', 4);
        $this->setSize('_var_currentCourseConfig_8c18ad18', 4);
        $this->setSize('_var_runState_8c2285c4', 0x9c);
        $this->config = $this->alloc(0x68);
        $this->initUint32($this->config + 0x04, $timeOfDay);
        $this->initUint32($this->addressOf('_var_currentCourseConfig_8c18ad18'), $this->config);
        $this->initUint32($this->addressOf('_var_currentSegment_8c228708'), $segment);
    }

    public function test_other_segment_starts_at_once(): void
    {
        $this->setup(0, 0);

        $this->call('_FUN_8c0366f4');

        $this->shouldCall('_GameEnterDrive_8c01306e');
        $this->shouldCall('_InputPollDrive_8c012970');
    }

    public function test_evening_course_starts_at_once(): void
    {
        $this->setup(1, 1);

        $this->call('_FUN_8c0366f4');

        $this->shouldCall('_GameEnterDrive_8c01306e');
        $this->shouldCall('_InputPollDrive_8c012970');
    }

    public function test_second_segment_installs_the_card(): void
    {
        $this->setup(1, 0);
        $times = $this->alloc(8);
        $this->initUint32($times + 4, 5000);
        $this->initUint32($this->config + 0x0c, $times);
        $card = $this->alloc(8);
        $this->initUint32(0xffffec, $card);

        $this->call('_FUN_8c0366f4');

        $this->shouldCall('_njSetBackColor')->with(0xff000000, 0xff000000, 0xff000000);
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x18, 5000 - 450);
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_FUN_8c036648'),
            0xfffff0,
            0xffffec,
            8,
        );
        $this->shouldWriteLong($card, 0);
        $this->shouldWriteLong($card + 4, 180);
    }
};
