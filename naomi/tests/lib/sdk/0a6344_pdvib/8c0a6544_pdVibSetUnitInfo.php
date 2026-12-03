<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_no_vibration_function(): void
    {
        [$dev, $info] = $this->device(0x00000001, 8, 0, 0, 0, 0);

        $this->call('_pdVibSetUnitInfo')->with(5, 9, $dev, $info, $this->alloc(8), 0);

        $this->shouldReturn(-2 & 0xffffffff);
    }

    public function test_no_data_transfer(): void
    {
        [$dev, $info] = $this->device(0x00000100, 7, 0, 0, 0, 0);

        $this->call('_pdVibSetUnitInfo')->with(5, 9, $dev, $info, $this->alloc(8), 0);

        $this->shouldReturn(-2 & 0xffffffff);
    }

    public function test_frequency_range(): void
    {
        // min under 15 kept (Ver 1.02)
        $this->check(0xa0, 7, 200, [1, 0, 1, 0], 7, 200, true);
    }

    public function test_fixed_frequency(): void
    {
        $this->check(0x51, 9, 200, [0, 1, 0, 1], 9, 9, false);
    }

    public function test_no_frequency(): void
    {
        $this->check(0xff, 9, 200, [1, 1, 1, 1], 0, 0, true);
    }

    public function test_unknown_frequency_mode(): void
    {
        $this->check(0x02, 9, 200, [0, 0, 0, 0], 0xff, 0xff, true);
    }

    /** dev (response, recvdata -> data[0..3] at +8) and info (function) */
    private function device(int $function, int $response, int $d0, int $vs1, int $d2, int $d3): array
    {
        $info = $this->alloc(0x78);
        $this->initUint32($info, $function);
        $recv = $this->alloc(0x10);
        $this->initUint8($recv + 8, $d0);
        $this->initUint8($recv + 9, $vs1);
        $this->initUint8($recv + 10, $d2);
        $this->initUint8($recv + 11, $d3);
        $dev = $this->alloc(0x10);
        $this->initUint8($dev + 4, $response);
        $this->initUint32($dev + 8, $recv);
        return [$dev, $info];
    }

    private function check(int $vs1, int $d2, int $d3, array $flags, int $min, int $max, bool $withUnit): void
    {
        // data[0]: unit 10, position 1, axis 2
        [$dev, $info] = $this->device(0x00000100, 8, 0xa6, $vs1, $d2, $d3);
        $ui = $this->alloc(8);
        $unit = $withUnit ? $this->alloc(4) : 0;

        $this->call('_pdVibSetUnitInfo')->with(5, 9, $dev, $info, $ui, $unit);

        if ($withUnit) {
            $this->shouldWriteLong($unit, 10);
        }
        $this->shouldWriteByte($ui, 1);
        $this->shouldWriteByte($ui + 1, 2);
        foreach ($flags as $i => $flag) {
            $this->shouldWriteByte($ui + 2 + $i, $flag);
        }
        $this->shouldWriteByte($ui + 6, $min);
        $this->shouldWriteByte($ui + 7, $max);
        $this->shouldReturn(0);
    }
};
