<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function entry(int $place): int
    {
        foreach (['_RouteGetLatch_8c01432a', '_AsqFreeQueues_8c011f7e', '_RenderStartFadeIn_8c022a9c',
            '_SndPlayAdx_8c010cd6', '_njSetBackColor'] as $fn) {
            $this->setSize($fn, 4);
        }
        $entry = $this->alloc(0xc4);
        $this->initUint32($entry + 0x00, 0);
        $this->initUint32($entry + 0x04, 1);
        $this->initUint32($entry + 0x08, $place);
        $this->initUint32($entry + 0x10, 2);
        return $entry;
    }

    public function test_loading(): void
    {
        $entry = $this->entry(3);

        $this->call('_nameEntryLoading_8c02a070')->with($entry);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
        $this->shouldReturn(0);
    }

    public function test_fades_in(): void
    {
        $entry = $this->entry(3);

        $this->call('_nameEntryLoading_8c02a070')->with($entry);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
        $this->shouldCall('_AsqFreeQueues_8c011f7e');
        $this->shouldCall('_RenderStartFadeIn_8c022a9c')->with(10);
        $this->shouldCall('_SndPlayAdx_8c010cd6')->with(0, 7);
        $this->shouldWriteLong($entry + 0x00, 1);
        $this->shouldCall('_njSetBackColor')->with(0xff131c46, 0xff131c46, 0xff131c46);
        $this->shouldReturn(0);
    }

    public function test_without_a_place_shows_the_ranking(): void
    {
        $entry = $this->entry(-1);

        $this->call('_nameEntryLoading_8c02a070')->with($entry);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
        $this->shouldCall('_AsqFreeQueues_8c011f7e');
        $this->shouldCall('_RenderStartFadeIn_8c022a9c')->with(10);
        $this->shouldCall('_SndPlayAdx_8c010cd6')->with(0, 7);
        $this->shouldCall('_showRanking_8c0294e4')->with(2, -1, 1);
        $this->shouldReturn(1);
    }
};
