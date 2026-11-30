<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function variants(int $word): int
    {
        $this->setSize('_CabinetQueueMacFile_8c0240a0', 4);
        $this->setSize('_var_currentCourse_8c1bb868', 0x54);
        $variants = $this->addressOf('_var_courseVariants_8c1d9138');
        $this->initUint32($variants, $word);
        $this->initUint32($variants + 4, -1);
        return $variants;
    }

    private function shouldQueue(int $layout, int $signal, int $humG, int $humM): void
    {
        $course = $this->addressOf('_var_currentCourse_8c1bb868');
        $this->shouldCall('_CabinetQueueMacFile_8c0240a0')->with($layout, $course + 0x24);
        $this->shouldCall('_CabinetQueueMacFile_8c0240a0')->with($signal, $course + 0x38);
        $this->shouldCall('_CabinetQueueMacFile_8c0240a0')->with($humG, $course + 0x30);
        $this->shouldCall('_CabinetQueueMacFile_8c0240a0')->with($humM, $course + 0x34);
    }

    public function test_course_0_steps_its_layout(): void
    {
        $variants = $this->variants(0x02000102);

        $this->call('_queueCourseMacFiles_8c02a2da')->with(0);

        $this->shouldWriteLong($variants + 4, 0);
        $this->shouldWriteLong($variants, 0x02000202);
        $this->shouldQueue(5, 13, 18, 19);
    }

    public function test_course_1_wraps(): void
    {
        $variants = $this->variants(0x02000102);

        $this->call('_queueCourseMacFiles_8c02a2da')->with(1);

        $this->shouldWriteLong($variants + 4, 1);
        $this->shouldWriteLong($variants, 0x02000100);
        $this->shouldQueue(0, 13, 16, 17);
    }

    public function test_course_2_steps_its_layout(): void
    {
        $variants = $this->variants(0x02000102);

        $this->call('_queueCourseMacFiles_8c02a2da')->with(2);

        $this->shouldWriteLong($variants + 4, 2);
        $this->shouldWriteLong($variants, 0x02010102);
        $this->shouldQueue(7, 14, 20, 21);
    }

    public function test_course_3_wraps(): void
    {
        $variants = $this->variants(0x02000102);

        $this->call('_queueCourseMacFiles_8c02a2da')->with(3);

        $this->shouldWriteLong($variants + 4, 3);
        $this->shouldWriteLong($variants, 0x00000102);
        $this->shouldQueue(9, 14, 22, 23);
    }

    public function test_other_courses_queue_nothing(): void
    {
        $this->variants(0);

        $this->call('_queueCourseMacFiles_8c02a2da')->with(4);
    }
};
