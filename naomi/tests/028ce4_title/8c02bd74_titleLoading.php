<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function task(int $direct): int
    {
        foreach (['_RouteGetLatch_8c01432a', '_AsqFreeQueues_8c011f7e', '_VmSelectMountAll_8c01940e',
            '_CabinetShouldShowWarning_8c0249a0', '_RenderStartFadeIn_8c022a9c', '_njSetBackColor'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $task = $this->alloc(0x10);
        $this->initUint32($task + 0x08, $direct);
        return $task;
    }

    private function shouldLoad(): int
    {
        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
        $this->shouldCall('_AsqFreeQueues_8c011f7e');
        $this->shouldCall('_VmSelectMountAll_8c01940e');
        return $this->addressOf('_var_menuState_8c1bc7a8');
    }

    public function test_waits_for_the_load(): void
    {
        $task = $this->task(0);

        $this->call('_titleLoading_8c02bd74')->with($task, 0);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
    }

    public function test_shows_the_warning_first(): void
    {
        $task = $this->task(0);

        $this->call('_titleLoading_8c02bd74')->with($task, 0);

        $menu = $this->shouldLoad();
        $this->shouldCall('_CabinetShouldShowWarning_8c0249a0')->andReturn(1);
        $this->shouldWriteLong($menu + 0x18, 1);
        $this->shouldWriteLong($menu + 0x68, 300);
        $this->shouldCall('_RenderStartFadeIn_8c022a9c')->with(10);
        $this->shouldCall('_njSetBackColor')->with(0xff000000, 0xff000000, 0xff000000);
    }

    public function test_goes_to_the_logos_once_warned(): void
    {
        $task = $this->task(0);

        $this->call('_titleLoading_8c02bd74')->with($task, 0);

        $menu = $this->shouldLoad();
        $this->shouldCall('_CabinetShouldShowWarning_8c0249a0')->andReturn(0);
        $this->shouldWriteLong($menu + 0x18, 2);
        $this->shouldCall('_RenderStartFadeIn_8c022a9c')->with(10);
        $this->shouldCall('_njSetBackColor')->with(0xffffffff, 0xffffffff, 0xffffffff);
    }

    public function test_direct_goes_to_the_title(): void
    {
        $task = $this->task(5);

        $this->call('_titleLoading_8c02bd74')->with($task, 0);

        $menu = $this->shouldLoad();
        $this->shouldWriteLong($task + 0x08, 1);
        $this->shouldWriteLong($menu + 0x18, 11);
        $this->shouldCall('_RenderStartFadeIn_8c022a9c')->with(10);
        $this->shouldCall('_njSetBackColor')->with(0xffffffff, 0xffffffff, 0xffffffff);
    }
};
