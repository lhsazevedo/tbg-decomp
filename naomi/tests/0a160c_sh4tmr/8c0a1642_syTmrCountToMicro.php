<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_1_28_us_a_count(): void
    {
        $this->call('_syTmrCountToMicro')->with(12345);

        $this->shouldCall('__modlu')->with(12345, 100)->using(new RiroCallingConvention())->andReturn(45);
        $this->shouldCall('__divlu')->with(45 * 128, 100)->using(new RiroCallingConvention())->andReturn(57);
        $this->shouldCall('__divlu')->with(12345, 100)->using(new RiroCallingConvention())->andReturn(123);
        $this->shouldReturn(123 * 128 + 57);
    }
};
