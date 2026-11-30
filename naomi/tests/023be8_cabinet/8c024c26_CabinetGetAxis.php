<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;

return new class extends TestCase {
    private function start(int $axis, int $reading, int $max, int $min): void
    {
        $this->setSize('__divls', 4);
        $this->initUint16($this->addressOf('_var_analogs_8c173f60') + $axis * 2, $reading << 8 | 0x55);
        $range = $this->addressOf('_var_settings_8c174164') + 0x1c + $axis * 4;
        $this->initUint8($range, $max);
        $this->initUint8($range + 1, $min);

        $this->call('_CabinetGetAxis_8c024c26')->with($axis);
    }

    public function test_0_is_the_raw_steering(): void
    {
        $this->start(0, 0x90, 0xff, 0);
        $this->shouldReturn(0x90);
    }

    public function test_the_pedals_are_rescaled_from_rest(): void
    {
        $this->start(1, 0x90, 0xd0, 0x30);
        $this->shouldCall('__divls')->with(0xff, 0xa0)->using(new RiroCallingConvention())->andReturn(1);
        $this->shouldReturn(0x60);
    }

    public function test_the_brake_too(): void
    {
        $this->start(2, 0x40, 0x80, 0x30);
        $this->shouldCall('__divls')->with(0xff, 0x50)->using(new RiroCallingConvention())->andReturn(3);
        $this->shouldReturn(0x30);
    }

    public function test_an_empty_range_counts_as_1(): void
    {
        $this->start(2, 0x40, 0x30, 0x30);
        $this->shouldCall('__divls')->with(0xff, 1)->using(new RiroCallingConvention())->andReturn(0xff);
        $this->shouldReturn(0x10 * 0xff);
    }
};
