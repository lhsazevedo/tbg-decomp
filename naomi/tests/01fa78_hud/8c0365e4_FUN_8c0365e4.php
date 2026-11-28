<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_SEGMENT_START_CARDS: the first segment of a day or night
// course starts behind card 14.
return new class extends TestCase {
    private function setup(int $segment, int $timeOfDay): void
    {
        $this->setSize('_var_currentSegment_8c228708', 4);
        $this->setSize('_var_currentCourseConfig_8c18ad18', 4);
        $config = $this->alloc(0x68);
        $this->initUint32($config + 0x04, $timeOfDay);
        $this->initUint32($this->addressOf('_var_currentCourseConfig_8c18ad18'), $config);
        $this->initUint32($this->addressOf('_var_currentSegment_8c228708'), $segment);
    }

    public function test_later_segment_starts_at_once(): void
    {
        $this->setup(1, 0);

        $this->call('_FUN_8c0365e4');

        $this->shouldCall('_GameEnterDrive_8c01306e');
        $this->shouldCall('_InputPollDrive_8c012970');
    }

    public function test_evening_course_starts_at_once(): void
    {
        $this->setup(0, 1);

        $this->call('_FUN_8c0365e4');

        $this->shouldCall('_GameEnterDrive_8c01306e');
        $this->shouldCall('_InputPollDrive_8c012970');
    }

    public function test_first_segment_installs_the_card(): void
    {
        $this->setup(0, 2);
        $card = $this->alloc(8);
        $this->initUint32(0xffffec, $card);

        $this->call('_FUN_8c0365e4');

        $this->shouldCall('_njSetBackColor')->with(0xff000000, 0xff000000, 0xff000000);
        $this->shouldCall('_TaskInstall_8c014ae8')->with(
            $this->addressOf('_var_tasks_8c1ba3c8'),
            $this->addressOf('_FUN_8c036578'),
            0xfffff0,
            0xffffec,
            8,
        );
        $this->shouldWriteLong($card, 0);
        $this->shouldWriteLong($card + 4, 180);
    }
};
