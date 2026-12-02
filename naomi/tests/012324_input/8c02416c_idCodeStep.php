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

    private function start(int $step, int $timer): int
    {
        $this->setSize('__quick_odd_mvn', 4);
        $this->setSize('_nlaGetSerialID', 4);
        $state = $this->alloc(0x30);
        $this->initUint32($state, 0);
        $this->initUint32($state + 4, $step);
        $this->initUint32($state + 8, $timer);

        $this->call('_idCodeStep_8c02416c')->with($state);

        $this->shouldCall('__quick_odd_mvn')->do($this->copies());
        $this->shouldWriteLong($state + 8, $timer + 1);
        return $state;
    }

    public function test_the_codes_first_switch_advances(): void
    {
        $state = $this->start(0, 0);
        // player 2's switch 0x100; any other of player 1's or 2's resets
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0xfffffeff)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0xff)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x100)->andReturn(0x100);
        $this->shouldWriteLong($state + 4, 1);
    }

    public function test_waits_for_the_switch(): void
    {
        $this->start(1, 0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0xf7)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0xff00)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 8)->andReturn(0);
    }

    public function test_a_wrong_switch_starts_over(): void
    {
        $state = $this->start(2, 10);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0xf7)->andReturn(1);
        $this->shouldWriteLong($state + 4, 0);
        $this->shouldWriteLong($state + 8, 0);
    }

    public function test_the_last_switch_shows_the_ids(): void
    {
        $state = $this->start(4, 0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0xfb)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0xff00)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 4)->andReturn(4);
        $this->shouldWriteLong($state, 1);
        $this->shouldWriteLong($state + 8, 0);
        $this->shouldCall('_nlaGetSerialID')->with($state + 0x0c, $state + 0x1d);
    }

    public function test_150_frames_starts_over(): void
    {
        $state = $this->start(3, 150);
        $this->shouldWriteLong($state + 4, 0);
        $this->shouldWriteLong($state + 8, 0);
        // the switch already read is the third 8
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0xf7)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0xff)->andReturn(0);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x100)->andReturn(0);
    }
};
