<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_fades_in_once_loaded(): void
    {
        $select = $this->alloc(0x7c);

        $this->call('_courseSelectLoading_8c02b674')->with($select);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
        $this->shouldCall('_AsqFreeQueues_8c011f7e');
        $this->shouldCall('_SndPlayAdx_8c010cd6')->with(0, 8);
        $this->shouldWriteLong($select + 0x0c, 1);
        $this->shouldCall('_RenderStartFadeIn_8c022a9c')->with(10);
        $this->shouldReturn(0);
    }

    public function test_waits_while_loading(): void
    {
        $select = $this->alloc(0x7c);

        $this->call('_courseSelectLoading_8c02b674')->with($select);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
        $this->shouldReturn(0);
    }
};
