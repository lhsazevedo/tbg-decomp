<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\CallingConventions\RiroCallingConvention;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

return new class extends TestCase {
    public function test_active_logic(): void
    {
        $this->runServer(0);
    }

    public function test_negative_logic(): void
    {
        $this->runServer(1);
    }

    private function runServer(int $logic): void
    {
        $per0 = $this->addressOf('_pdgPeripheral');
        $this->initUint32($this->addressOf('_pdgLogic'), $logic);
        $devs = [];
        for ($i = 0; $i < 24; $i++) {
            $this->initUint32($per0 + $i * 52 + 8, 0x1000 + $i);
            $dm = $this->alloc(16);
            $info = $this->alloc(0x78);
            // root ports: 0 a connected controller, 6 no controller function,
            // 12 not connected, 18 not a data transfer
            $this->initUint32($info, [0 => 1, 6 => 0x100, 12 => 0x20, 18 => 1][$i] ?? 1);
            $this->initUint8($dm + 2, $i === 12 ? 1 : 0);
            $this->initUint8($dm + 4, $i === 18 ? 7 : 8);
            $devs[$i] = [$dm, $info];
        }

        $this->call('_pdExecPeripheralServerUser');

        for ($i = 0; $i < 24; $i++) {
            [$dm, $info] = $devs[$i];
            $per = $per0 + $i * 52;
            $on = 0x1000 + $i;
            $this->shouldCall('_kdGetDevice')->with($i)->andReturn($dm);
            $this->shouldCall('_kdGetDeviceInfo')->with($i)->andReturn($info);
            $this->shouldWriteLong($per + 48, $info);
            $this->shouldWriteLong($per + 44, $on);
            $this->shouldCall('__pd_peripheral_error')->with($per, $info, $dm)->andReturn(0x30 + $i);
            $this->shouldWriteLong($this->addressOf('_pdgPerError') + $i * 4, 0x30 + $i);
            $this->shouldCall('__modls')->with($i, 6)->using(new RiroCallingConvention())->andReturn($i % 6);
            if ($i % 6 !== 0) {
                $this->shouldWriteLong($per + 36, $info + 20);
                continue;
            }
            if ($i === 0) {
                $this->shouldCall('__pd_peripheral_set_id')->with($per, $info);
                $this->shouldCall('__pd_peripheral_set_data')->with($per, $dm, $i)
                    ->do(function () use ($per) {
                        $this->memory->writeUInt32($per + 8, U32::of(0x00ff1001));
                    });
                $old = $on;
                $on = 0x00ff1001;
            } else {
                $old = $on;
                $this->shouldCall('__pd_peripheral_set_null')->with($per);
            }
            $off = ~$on & 0xffffffff;
            $this->shouldWriteLong($per + 12, $off);
            $xor = $on ^ $old;
            if ($logic === 0) {
                $this->shouldWriteLong($per + 16, $xor & $on);
                $this->shouldWriteLong($per + 20, $xor & $off);
            } else {
                $xor ^= 0xffffffff;
                $this->shouldWriteLong($per + 16, $xor | $on);
                $this->shouldWriteLong($per + 20, $xor | $off);
            }
        }
    }
};
