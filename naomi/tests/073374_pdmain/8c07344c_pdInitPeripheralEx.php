<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_initializes_kaede(): void
    {
        $permap = $this->alloc(16);
        $recv = $this->alloc(4);
        $send = $this->alloc(4);

        $this->call('_pdInitPeripheralEx')->with(1, $permap, $recv, $send, 3);

        $this->header(1);
        $this->shouldWriteLongTo('_pdgKaedeInitFlag', 1);
        $this->shouldCall('_kdInitSystemEx')->with($permap, $recv, $send, 3);
        $this->ports();
    }

    public function test_without_buffers_leaves_kaede_alone(): void
    {
        $this->call('_pdInitPeripheralEx')->with(0, $this->alloc(16), 0, $this->alloc(4), 3);

        $this->header(0);
        $this->ports();
    }

    private function header(int $logic): void
    {
        $this->shouldWriteLongTo('_pdgLogic', $logic);
        $this->shouldWriteLongTo('_pdgKaedeInitFlag', 0);
        $this->shouldWriteLongTo('_pdgEnableSupport', 1);
        $this->shouldWriteLongTo('_pdgGunMode', 0);
        $this->shouldCall('_memset')->with($this->addressOf('_pdgPeripheral'), 0, 24 * 52);
    }

    private function ports(): void
    {
        $per = $this->addressOf('_pdgPeripheral');
        for ($i = 0; $i < 24; $i++) {
            $info = 0x100 + $i;
            $this->shouldCall('_kdGetDeviceInfo')->with($i)->andReturn($info);
            $this->shouldWriteLong($per + $i * 52 + 48, $info);
            $this->shouldCall('__pd_peripheral_set_null')->with($per + $i * 52);
            $this->shouldWriteLong($this->addressOf('_pdgPerError') + $i * 4, 0);
            $this->shouldWriteByte($this->addressOf('_old_l') + $i, 0);
            $this->shouldWriteByte($this->addressOf('_old_r') + $i, 0);
        }
        $this->shouldWriteByteTo('_pdgThOn', 0xc0);
        $this->shouldWriteByteTo('_pdgThOff', 0xa0);
    }
};
