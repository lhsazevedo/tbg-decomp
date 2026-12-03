<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_transmit_again_retries(): void
    {
        $this->check(0xfc, 0xff0000fc);
    }

    public function test_no_response_is_ok(): void
    {
        $this->check(0xff, 0);
    }

    public function test_data_transfer_is_ok(): void
    {
        $this->check(0x08, 0);
    }

    public function test_device_status_is_ok(): void
    {
        $this->check(0x05, 0);
    }

    public function test_device_all_status_is_ok(): void
    {
        $this->check(0x06, 0);
    }

    public function test_zero_is_ok(): void
    {
        $this->check(0x00, 0);
    }

    public function test_other_responses_are_errors(): void
    {
        $this->check(0x07, 0xff000000);
    }

    private function check(int $response, int $error): void
    {
        $dev = $this->alloc(16);
        $this->initUint8($dev + 4, $response);

        $this->call('__pd_peripheral_error')->with($this->alloc(52), $this->alloc(0x78), $dev);

        $this->shouldReturn($error);
    }
};
