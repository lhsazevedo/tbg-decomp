<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    /* clock is the count's length in 10 ns */
    private function convert(int $clock, int $length): void
    {
        $count = 12345;

        $this->call('_syTmrGenCountToMicro')->with($count, $clock);

        $this->shouldCall('__modlu')->with($count, 100)->using(new RiroCallingConvention())->andReturn(45);
        $this->shouldCall('__divlu')->with(45 * $length, 100)->using(new RiroCallingConvention())->andReturn(intdiv(45 * $length, 100));
        $this->shouldCall('__divlu')->with($count, 100)->using(new RiroCallingConvention())->andReturn(123);
        $this->shouldReturn(123 * $length + intdiv(45 * $length, 100));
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
