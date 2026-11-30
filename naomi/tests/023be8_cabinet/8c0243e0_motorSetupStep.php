<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function copies(): callable
    {
        return function () {
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8(
                    $this->registers[1]->value + $i,
                    $this->memory->readUInt8($this->registers[2]->value + $i)
                );
            }
        };
    }

    private function start(int $step, int $count): int
    {
        $this->setSize('__slow_mvn', 4);
        $this->setSize('_TitleShowCourseSelect_8c02b7ba', 4);
        $settings = $this->addressOf('_var_settings_8c174164');
        $this->initUint8($settings + 0x171, 2);
        $this->initUint8($settings + 0x1c + 2, 0x7c);
        $state = $this->alloc(0x0c);
        $this->initUint32($state, $step);
        $this->initUint32($state + 8, $count);

        $this->call('_motorSetupStep_8c0243e0')->with($state);

        // the model letters, D G J
        $this->shouldCall('__slow_mvn')->do($this->copies());
        return $state;
    }

    public function test_0_announces(): void
    {
        $state = $this->start(0, 0);
        $this->shouldCall('_CabinetMotorSend_8c024554')->with(0xfe - 0x100);
        $this->shouldWriteLong($state, 1);
        $this->shouldReturn(0);
    }

    public function test_1_sends_the_model(): void
    {
        $state = $this->start(1, 2);
        $this->shouldCall('_CabinetMotorSend_8c024554')->with(ord('J'));
        $this->shouldWriteLong($state, 2);
        $this->shouldWriteLong($state + 8, 3);
        $this->shouldReturn(0);
    }

    public function test_past_5_steps_skip_one(): void
    {
        $state = $this->start(2, 5);
        $this->shouldCall('_CabinetMotorSend_8c024554')->with(0xf6 - 0x100);
        $this->shouldWriteLong($state, 3);
        $this->shouldWriteLong($state + 8, 6);
        $this->shouldWriteLong($state + 8, 0);
        $this->shouldWriteLong($state, 4);
        $this->shouldReturn(0);
    }

    public function test_3_sends_the_centres_high_nibble(): void
    {
        $state = $this->start(3, 0);
        $this->shouldCall('_CabinetMotorSend_8c024554')->with(0xd7 - 0x100);
        $this->shouldWriteLong($state, 4);
        $this->shouldWriteLong($state + 8, 1);
        $this->shouldReturn(0);
    }

    public function test_4_sends_its_low_nibble(): void
    {
        $state = $this->start(4, 0);
        $this->shouldCall('_CabinetMotorSend_8c024554')->with(0xcc - 0x100);
        $this->shouldWriteLong($state, 5);
        $this->shouldWriteLong($state + 8, 1);
        $this->shouldReturn(0);
    }

    public function test_5_waits_30_frames(): void
    {
        $state = $this->start(5, 29);
        $this->shouldWriteLong($state + 8, 30);
        $this->shouldReturn(0);
    }

    public function test_then_calls_title_and_is_done(): void
    {
        $state = $this->start(5, 30);
        $this->shouldWriteLong($state + 8, 31);
        $this->shouldCall('_TitleShowCourseSelect_8c02b7ba');
        $this->shouldReturn(1);
    }
};
