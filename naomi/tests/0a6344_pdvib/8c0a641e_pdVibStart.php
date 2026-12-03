<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // vibdata[16], measured
    private int $vibdata = 0xffff9c;

    public function test_no_vibrator(): void
    {
        $this->call('_pdVibStart')->with(1, $this->alloc(8), 1);

        $this->shouldCall('_pdVibIsReady')->with(1)->andReturn(0);
        $this->shouldReturn(-2 & 0xffffffff);
    }

    public function test_packs_each_unit(): void
    {
        $this->check(0, 0);
    }

    public function test_busy(): void
    {
        $this->check(-1, -1);
    }

    private function check(int $kdRet, int $ret): void
    {
        // unit, flag, power, freq, inc
        $params = [
            [1, 0x01, 1, 10, 9],      // power 1 -> 2; freq under 15 kept (Ver 1.02)
            [2, 0x80, -1, 30, 4],     // converging: power -1 kept, inc sent
            [3, 0x08, 0, 20, 6],      // diverging, power 0
            [4, 0x00, -1, 15, 3],     // power -1 -> -2; inc dropped
        ];
        $expected = [
            0x11, 0x20, 10, 0,
            0x20, 0x81, 30, 4,
            0x30, 0x08, 20, 6,
            0x40, 0x02, 15, 0,
        ];
        $param = $this->alloc(8 * count($params));
        foreach ($params as $i => [$unit, $flag, $power, $freq, $inc]) {
            $this->initUint8($param + 8 * $i, $unit);
            $this->initUint8($param + 8 * $i + 1, $flag);
            $this->initUint8($param + 8 * $i + 2, $power & 0xff);
            $this->initUint8($param + 8 * $i + 3, $freq);
            $this->initUint8($param + 8 * $i + 4, $inc);
        }

        $this->call('_pdVibStart')->with(1, $param, count($params));

        $this->shouldCall('_pdVibIsReady')->with(1)->andReturn(1);
        $vibdata = $this->vibdata;
        $this->shouldCall('_kdSetSetCondition')->with(1, 0x100, $this->vibdata, count($params))
            ->do(function () use ($expected, $vibdata) {
                foreach ($expected as $i => $byte) {
                    if ($this->readUInt8($vibdata + $i)->value !== $byte) {
                        throw new \Exception('vibdata ' . $i);
                    }
                }
            })
            ->andReturn($kdRet);
        $this->shouldReturn($ret & 0xffffffff);
    }
};
