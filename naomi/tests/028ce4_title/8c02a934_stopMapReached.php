<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function map(int $timer): int
    {
        foreach (['_CabinetGetSwitches_8c024c7e', '_RenderStartFadeOut_8c022b60', '_sdMidiStopAll',
            '_var_prevStopSegment_8c22870c'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->initUint32($this->addressOf('_var_prevStopSegment_8c22870c'), 5);
        $map = $this->alloc(0x24);
        $this->initUint32($map + 0x10, 1);
        $this->initUint32($map + 0x18, $timer);
        return $map;
    }

    private function shouldEnd(int $map): void
    {
        $this->shouldWriteLong($map + 0x10, 2);
        $this->shouldCall('_RenderStartFadeOut_8c022b60')->with(5);
        $this->shouldCall('_sdMidiStopAll');
    }

    public function test_waits(): void
    {
        $map = $this->map(200);

        $this->call('_stopMapReached_8c02a934')->with($map);

        $this->shouldWriteLong($map + 0x18, 199);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldCall('_drawStopMapReached_8c02a7a4')->with($map, 4);
        $this->shouldReturn(0);
    }

    public function test_the_start_switch_ends_it(): void
    {
        $map = $this->map(200);

        $this->call('_stopMapReached_8c02a934')->with($map);

        $this->shouldWriteLong($map + 0x18, 199);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0x80);
        $this->shouldEnd($map);
        $this->shouldCall('_drawStopMapReached_8c02a7a4')->with($map, 4);
        $this->shouldReturn(0);
    }

    public function test_the_last_120_frames_draw_the_map(): void
    {
        $map = $this->map(120);

        $this->call('_stopMapReached_8c02a934')->with($map);

        $this->shouldWriteLong($map + 0x18, 119);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldCall('_drawStopMapReached_8c02a7a4')->with($map, 4);
        $this->shouldCall('_drawMap_8c02a4e6')->with($map);
        $this->shouldReturn(0);
    }

    public function test_the_time_ends_it(): void
    {
        $map = $this->map(0);

        $this->call('_stopMapReached_8c02a934')->with($map);

        $this->shouldWriteLong($map + 0x18, -1);
        $this->shouldEnd($map);
        $this->shouldCall('_drawStopMapReached_8c02a7a4')->with($map, 4);
        $this->shouldCall('_drawMap_8c02a4e6')->with($map);
        $this->shouldReturn(0);
    }
};
