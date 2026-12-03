<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    /* clock is the count's length in 10 ns */
    private function convert(int $clock, int $length): void
    {
        $micro = 1234567;
        $mod = $micro % $length;

        $this->call('_syTmrGenMicroToCount')->with($micro, $clock);

        $this->shouldCall('__modlu')->with($micro, $length)->using(new RiroCallingConvention())->andReturn($mod);
        $this->shouldCall('__divlu')->with($mod * 100, $length)->using(new RiroCallingConvention())->andReturn(intdiv($mod * 100, $length));
        $this->shouldCall('__divlu')->with($micro, $length)->using(new RiroCallingConvention())->andReturn(intdiv($micro, $length));
        $this->shouldReturn(intdiv($micro, $length) * 100 + intdiv($mod * 100, $length));
    }

    public function test_p4(): void
    {
        $this->convert(0, 8);
    }

    public function test_p16(): void
    {
        $this->convert(1, 32);
    }

    public function test_p64(): void
    {
        $this->convert(2, 128);
    }

    public function test_p256(): void
    {
        $this->convert(3, 512);
    }

    public function test_p1024(): void
    {
        $this->convert(4, 2048);
    }

    public function test_unknown_clock_is_p64(): void
    {
        $this->convert(5, 128);
    }
};
