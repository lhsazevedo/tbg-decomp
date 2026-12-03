<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // data[5], measured
    private int $data = 0xffffd8;

    public function test_no_vibrator(): void
    {
        $this->call('_pdVibSetStopTime')->with(2, $this->alloc(4), $this->alloc(4), 1);

        $this->shouldCall('_pdVibIsReady')->with(2)->andReturn(0);
        $this->shouldReturn(-2 & 0xffffffff);
    }

    public function test_sends_unit_mask_and_times(): void
    {
        $this->check(0, 0);
    }

    public function test_busy(): void
    {
        $this->check(-1, -1);
    }

    private function check(int $kdRet, int $ret): void
    {
        $unit = $this->alloc(4);
        $time = $this->alloc(4);
        $this->initUint8($unit, 0);
        $this->initUint8($unit + 1, 2);
        $this->initUint8($unit + 2, 3);
        $this->initUint8($time, 5);
        $this->initUint8($time + 1, 7);
        $this->initUint8($time + 2, 9);

        $this->call('_pdVibSetStopTime')->with(2, $unit, $time, 3);

        $this->shouldCall('_pdVibIsReady')->with(2)->andReturn(1);
        // (3 + 2 + 3) >> 2 = 2 words: the unit mask 0x000d, big-endian, then the times
        $data = $this->data;
        $this->shouldCall('_kdSetBlockWrite')->with(2, 0x100, 0, 0, 0, $this->data, 2)
            ->do(function () use ($data) {
                foreach ([0x00, 0x0d, 5, 7, 9, 0, 0, 0, 0, 0] as $i => $byte) {
                    if ($this->readUInt8($data + $i)->value !== $byte) {
                        throw new \Exception('data ' . $i);
                    }
                }
            })
            ->andReturn($kdRet);
        $this->shouldReturn($ret & 0xffffffff);
    }
};
