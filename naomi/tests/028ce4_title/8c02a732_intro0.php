<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function intro(int $timer): int
    {
        foreach (['_CabinetGetSwitches_8c024c7e', '_RenderStartFadeOut_8c022b60', '_SndStopAllAdx_8c010c7c'] as $fn) {
            $this->setSize($fn, 4);
        }
        $intro = $this->alloc(0x24);
        $this->initUint32($intro + 0x10, 1);
        $this->initUint32($intro + 0x18, $timer);
        return $intro;
    }

    private function shouldEnd(int $intro): void
    {
        $this->shouldWriteLong($intro + 0x10, 2);
        $this->shouldCall('_RenderStartFadeOut_8c022b60')->with(5);
        $this->shouldCall('_SndStopAllAdx_8c010c7c');
    }

    public function test_waits(): void
    {
        $intro = $this->intro(5);

        $this->call('_intro0_8c02a732')->with($intro);

        $this->shouldWriteLong($intro + 0x18, 4);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0);
        $this->shouldCall('_drawIntro0_8c02a678')->with($intro);
        $this->shouldReturn(0);
    }

    public function test_the_start_switch_ends_it(): void
    {
        $intro = $this->intro(5);

        $this->call('_intro0_8c02a732')->with($intro);

        $this->shouldWriteLong($intro + 0x18, 4);
        $this->shouldCall('_CabinetGetSwitches_8c024c7e')->with(1, 0x80)->andReturn(0x80);
        $this->shouldEnd($intro);
        $this->shouldCall('_drawIntro0_8c02a678')->with($intro);
        $this->shouldReturn(0);
    }

    public function test_the_time_ends_it(): void
    {
        $intro = $this->intro(0);

        $this->call('_intro0_8c02a732')->with($intro);

        $this->shouldWriteLong($intro + 0x18, -1);
        $this->shouldEnd($intro);
        $this->shouldCall('_drawIntro0_8c02a678')->with($intro);
        $this->shouldReturn(0);
    }
};
