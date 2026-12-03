<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_vibration_function_is_ready(): void
    {
        $this->check(0x00000101, 1);
    }

    public function test_no_vibration_function_is_not_ready(): void
    {
        $this->check(0x00000001, 0);
    }

    private function check(int $function, int $ready): void
    {
        $info = $this->alloc(0x78);
        $this->initUint32($info, $function);

        $this->call('_pdVibIsReady')->with(4);

        $this->shouldCall('_kdGetDeviceInfo')->with(4)->andReturn($info);
        $this->shouldReturn($ready);
    }
};
