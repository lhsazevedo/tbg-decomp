<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    // ctl, measured
    private int $ctl = 0xffffec;

    public function test_controller_info_fails(): void
    {
        [$per, $info] = $this->setup(1);

        $this->call('__pd_peripheral_set_id')->with($per, $info);

        $this->shouldCall('_kdDevGetControllerInfo')->with($this->ctl, $info)->andReturn(-1 & 0xffffffff);
        $this->shouldWriteLong($per + 4, 0);
        $this->shouldWriteLong($per, 0);
    }

    public function test_little_endian_device(): void
    {
        [$per, $info] = $this->setup(1);

        $this->call('__pd_peripheral_set_id')->with($per, $info);

        $this->controllerInfo($info, 0x000f00ff);
        $this->shouldCall('_kdGetDriverMode')->with(5)->andReturn(0);
        $this->identify($per, $info, 0x000f00ff);
    }

    public function test_big_endian_device(): void
    {
        [$per, $info] = $this->setup(1);

        $this->call('__pd_peripheral_set_id')->with($per, $info);

        $this->controllerInfo($info, 0x12345678);
        $this->shouldCall('_kdGetDriverMode')->with(5)->andReturn(1);
        $this->shouldCall('_convert_support')->with(0x12345678)->andReturn(0xabcd);
        $this->identify($per, $info, 0xabcd);
    }

    public function test_no_controller_function_reads_ctl_as_left(): void
    {
        [$per, $info] = $this->setup(0x20);
        $this->initUint32($this->ctl, 0x55);

        $this->call('__pd_peripheral_set_id')->with($per, $info);

        $this->shouldCall('_kdGetDriverMode')->with(5)->andReturn(0);
        $this->identify($per, $info, 0x55);
    }

    private function setup(int $function): array
    {
        $per = $this->alloc(52);
        $info = $this->alloc(0x78);
        $this->initUint32($info, $function);
        return [$per, $info];
    }

    private function controllerInfo(int $info, int $button): void
    {
        $ctl = $this->ctl;
        $this->shouldCall('_kdDevGetControllerInfo')->with($ctl, $info)
            ->do(function () use ($ctl, $button) {
                $this->memory->writeUInt32($ctl, U32::of($button));
            })
            ->andReturn(0);
    }

    private function identify(int $per, int $info, int $support): void
    {
        $this->shouldWriteLong($per + 4, $support);
        $this->shouldWriteLong($per, $support);
        $this->shouldWriteLong($per + 36, $info + 20);
    }
};
