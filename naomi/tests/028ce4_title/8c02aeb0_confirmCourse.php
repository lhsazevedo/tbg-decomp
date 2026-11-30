<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function select(int $timer): int
    {
        $select = $this->alloc(0x7c);
        $this->initUint32($select + 0x10, $timer);
        $this->initUint32($select + 0x34, 200);
        return $select;
    }

    private function shouldConfirm(int $select): void
    {
        $this->shouldCall('_SndMidiResetFxAndPlay_8c010846')->with(0, 8);
        $this->shouldCall('_RenderStartFadeOut_8c022b60')->with(30);
        $this->shouldWriteLong($select + 0x0c, 3);
    }

    public function test_time_up_confirms(): void
    {
        $select = $this->select(0);

        $this->call('_confirmCourse_8c02aeb0')->with($select);

        $this->shouldConfirm($select);
    }

    public function test_accelerator_confirms(): void
    {
        $select = $this->select(100);

        $this->call('_confirmCourse_8c02aeb0')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(201);
        $this->shouldConfirm($select);
    }

    public function test_start_confirms(): void
    {
        $select = $this->select(100);

        $this->call('_confirmCourse_8c02aeb0')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(200);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 2)->andReturn(2);
        $this->shouldConfirm($select);
    }

    public function test_otherwise_waits(): void
    {
        $select = $this->select(100);

        $this->call('_confirmCourse_8c02aeb0')->with($select);

        $this->shouldCall('_CabinetGetAxis_8c024c26')->with(1)->andReturn(200);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 2)->andReturn(0);
    }
};
