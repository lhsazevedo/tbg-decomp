<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function entry(int $kind, int $count, int $accelHeld, int $brakeHeld): int
    {
        foreach (['_njSetTexture', '_njQuadTextureStart', '_njSetQuadTexture', '_njQuadTextureEnd',
            '_CabinetGetAxis_8c024c26', '_CabinetGetSwitches_8c024c7e', '_CabinetSetRankName_8c0246c2'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->initUint32($this->addressOf('_var_rankingSheet_8c1d912c'), 0x00c0ffe4);
        $entry = $this->alloc(0xc4);
        $this->initUint32($entry + 0x00, 3);
        $this->initUint32($entry + 0x04, 1);
        $this->initUint32($entry + 0x08, 6);
        $this->initUint32($entry + 0x10, 2);
        // accelerator 100, brake 120
        $this->initUint8($entry + 0x16, 100);
        $this->initUint8($entry + 0x17, 120);
        $this->initUint32($entry + 0x18, $kind);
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
        $entry = $this->entry(0, 3, 1, 1);

        $this->call('_nameEntryConfirm_8c029d40')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldRelease($entry, 99, 120);
    }

    public function test_the_accelerator_accepts_the_name(): void
    {
        $entry = $this->entry(3, 3, 0, 0);

        $this->call('_nameEntryConfirm_8c029d40')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(101);
        $this->shouldCall('_filterName_8c02951e')->with($entry + 0xb8);
        $this->shouldWriteLong($entry + 0x00, 4);
        $this->shouldCall('_CabinetSetRankName_8c0246c2')->with(1, 6, $entry + 0xbc);
        $this->shouldCall('_showRanking_8c0294e4')->with(2, 6, 1);
        $this->shouldRelease($entry, 101, 119);
    }

    public function test_the_start_switch_held_does_nothing(): void
    {
        $entry = $this->entry(3, 3, 1, 0);

        $this->call('_nameEntryConfirm_8c029d40')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(100);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 2)->andReturn(2);
        $this->shouldRelease($entry, 100, 120);
    }

    public function test_the_brake_takes_a_letter_back(): void
    {
        $entry = $this->entry(3, 3, 0, 0);

        $this->call('_nameEntryConfirm_8c029d40')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(100);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 2)->andReturn(0);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn(121);
        $this->shouldWriteLong($entry + 0x00, 2);
        $this->shouldWriteByte($entry + 0xbe, 0xff);
        $this->shouldWriteByte($entry + 0xc0, 1);
        $this->shouldWriteLong($entry + 0xb8, 2);
        $this->shouldRelease($entry, 100, 121);
    }

    public function test_the_count_stops_at_zero(): void
    {
        $entry = $this->entry(3, 0, 0, 0);

        $this->call('_nameEntryConfirm_8c029d40')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(100);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 2)->andReturn(0);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn(121);
        $this->shouldWriteLong($entry + 0x00, 2);
        // letters_0x04[-1] is count_0x00's top byte
        $this->shouldWriteByte($entry + 0xbb, 0xff);
        $this->shouldWriteByte($entry + 0xc0, 1);
        $this->shouldWriteLong($entry + 0xb8, 0xfeffffff);
        $this->shouldWriteLong($entry + 0xb8, 0);
        $this->shouldRelease($entry, 100, 121);
    }

    public function test_the_brake_held_does_nothing(): void
    {
        $entry = $this->entry(3, 3, 0, 1);

        $this->call('_nameEntryConfirm_8c029d40')->with($entry);

        $this->shouldDraw($entry);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(100);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 2)->andReturn(0);
        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(2)->andReturn(121);
        $this->shouldRelease($entry, 100, 121);
    }
};
