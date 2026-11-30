<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function entry(int $kind, int $first, int $count, int $accelHeld = 0, int $brakeHeld = 0): int
    {
        foreach (['_njSetTexture', '_njQuadTextureStart', '_njSetQuadTexture', '_njQuadTextureEnd',
            '_CabinetGetAxis_8c024c26', '_CabinetGetSwitches_8c024c7e', '_CabinetSetRankName_8c0246c2'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->initUint32($this->addressOf('_var_rankingSheet_8c1d912c'), 0x00c0ffe4);
        $entry = $this->alloc(0xc4);
        $this->initUint32($entry + 0x00, 2);
        $this->initUint32($entry + 0x04, 1);
        $this->initUint32($entry + 0x08, 6);
        $this->initUint32($entry + 0x10, 2);
        // steering 140-116, accelerator 100, brake 120
        $this->initUint8($entry + 0x14, 140);
        $this->initUint8($entry + 0x15, 116);
        $this->initUint8($entry + 0x16, 100);
        $this->initUint8($entry + 0x17, 120);
        $this->initUint32($entry + 0x18, $kind);
        $this->initUint32($entry + 0x20, $first);
        $this->initUint32($entry + 0xb8, $count);
        $this->initUint8($entry + 0xbf, $accelHeld);
        $this->initUint8($entry + 0xc0, $brakeHeld);
        return $entry;
    }

    private function shouldDraw(int $entry): void
    {
        $this->shouldCall('_njSetTexture')->with(0x00c0ffe4);
        $this->shouldCall('_njQuadTextureStart')->with(1);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0xffffffff);
        $this->shouldCall('_drawFrame_8c029c1a')->with($entry);
        $this->shouldCall('_drawWheel_8c029c02')->with($entry);
        $this->shouldCall('_drawTimer_8c0296fc')->with($entry);
        $this->shouldCall('_drawName_8c0295f0')->with($entry);
        $this->shouldCall('_njQuadTextureEnd');
    }

    private function shouldReadPedals(int $accel, int $switches, int $brake = 0): void
    {
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($accel);
        if ($accel <= 100) {
            $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 2)->andReturn($switches);
            if ($switches == 0) {
                $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($brake);
            }
        }
    }

    private function shouldRelease(int $entry, int $accel, int $brake): void
    {
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn($accel);
        if ($accel < 100) {
            $this->shouldWriteByte($entry + 0xbf, 0);
        }
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn($brake);
        if ($brake < 120) {
            $this->shouldWriteByte($entry + 0xc0, 0);
        }
        $this->shouldCall('_finishNameEntry_8c02959c')->with($entry);
        $this->shouldReturn(0);
    }

    public function test_waits_for_the_wheel(): void
    {
        $entry = $this->entry(1, 0, 0, 1, 1);

        $this->call('_nameEntryInput_8c029e5c')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldRelease($entry, 99, 119);
    }

    public function test_steering_right_turns_the_wheel(): void
    {
        $entry = $this->entry(3, 0, 0);

        $this->call('_nameEntryInput_8c029e5c')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(115);
        $this->shouldCall('_stepFrames_8c0297f4')->with(116, 115, 1)->andReturn(16);
        $this->shouldCall('_wheelStart_8c029818')->with($entry + 0x18, 1, 16.0);
        $this->shouldReadPedals(100, 0, 120);
        $this->shouldRelease($entry, 100, 120);
    }

    public function test_steering_left_turns_the_wheel(): void
    {
        $entry = $this->entry(3, 0, 0);

        $this->call('_nameEntryInput_8c029e5c')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(141);
        // the right threshold, as NAOMI passes it
        $this->shouldCall('_stepFrames_8c0297f4')->with(116, 141, 0)->andReturn(8);
        $this->shouldCall('_wheelStart_8c029818')->with($entry + 0x18, 0, 8.0);
        $this->shouldReadPedals(100, 0, 120);
        $this->shouldRelease($entry, 100, 120);
    }

    public function test_end_accepts_the_name(): void
    {
        $entry = $this->entry(3, 26, 1);

        $this->call('_nameEntryInput_8c029e5c')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(140);
        $this->shouldReadPedals(101, 0);
        $this->shouldWriteByte($entry + 0xbf, 1);
        $this->shouldCall('_filterName_8c02951e')->with($entry + 0xb8);
        $this->shouldWriteLong($entry + 0x00, 4);
        $this->shouldCall('_CabinetSetRankName_8c0246c2')->with(1, 6, $entry + 0xbc);
        $this->shouldCall('_showRanking_8c0294e4')->with(2, 6, 1);
        $this->shouldReturn(0);
    }

    public function test_the_start_switch_takes_a_letter(): void
    {
        $entry = $this->entry(3, 5, 0);

        $this->call('_nameEntryInput_8c029e5c')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(116);
        $this->shouldReadPedals(100, 2);
        $this->shouldWriteByte($entry + 0xbf, 1);
        $this->shouldWriteByte($entry + 0xbc, 9);
        $this->shouldWriteLong($entry + 0xb8, 1);
        $this->shouldRelease($entry, 100, 120);
    }

    public function test_the_last_letter_wraps_and_settles_backwards(): void
    {
        $entry = $this->entry(3, 28, 2);

        $this->call('_nameEntryInput_8c029e5c')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(116);
        $this->shouldReadPedals(101, 0);
        $this->shouldWriteByte($entry + 0xbf, 1);
        $this->shouldWriteByte($entry + 0xbe, 1);
        $this->shouldWriteLong($entry + 0xb8, 3);
        $this->shouldWriteLong($entry + 0x00, 3);
        $this->shouldWriteLong($entry + 0x1c, 1);
        $this->shouldCall('_wheelStart_8c029818')->with($entry + 0x18, 2, 5.0);
        $this->shouldRelease($entry, 101, 120);
    }

    public function test_the_last_letter_settles_forwards(): void
    {
        $entry = $this->entry(3, 12, 2);

        $this->call('_nameEntryInput_8c029e5c')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(116);
        $this->shouldReadPedals(101, 0);
        $this->shouldWriteByte($entry + 0xbf, 1);
        $this->shouldWriteByte($entry + 0xbe, 16);
        $this->shouldWriteLong($entry + 0xb8, 3);
        $this->shouldWriteLong($entry + 0x00, 3);
        $this->shouldWriteLong($entry + 0x1c, 0);
        $this->shouldCall('_wheelStart_8c029818')->with($entry + 0x18, 2, 5.0);
        $this->shouldRelease($entry, 101, 120);
    }

    public function test_the_accelerator_held_does_nothing(): void
    {
        $entry = $this->entry(3, 12, 2, 1);

        $this->call('_nameEntryInput_8c029e5c')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(116);
        $this->shouldReadPedals(101, 0);
        $this->shouldRelease($entry, 101, 120);
    }

    public function test_the_brake_takes_a_letter_back(): void
    {
        $entry = $this->entry(3, 12, 2);

        $this->call('_nameEntryInput_8c029e5c')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(116);
        $this->shouldReadPedals(100, 0, 121);
        $this->shouldWriteByte($entry + 0xbd, 0xff);
        $this->shouldWriteByte($entry + 0xc0, 1);
        $this->shouldWriteLong($entry + 0xb8, 1);
        $this->shouldRelease($entry, 100, 121);
    }

    public function test_the_brake_without_letters_does_nothing(): void
    {
        $entry = $this->entry(3, 12, 0);

        $this->call('_nameEntryInput_8c029e5c')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(0)->andReturn(116);
        $this->shouldReadPedals(100, 0, 121);
        $this->shouldRelease($entry, 100, 121);
    }
};
