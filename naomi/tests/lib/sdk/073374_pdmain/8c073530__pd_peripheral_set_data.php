<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const ANALOG = 0x003f0000;

    public function test_triggers_past_on_threshold(): void
    {
        // L (data[3]) and R (data[2]) pressed: their bits clear
        $per = $this->check(0, self::ANALOG, [0x34, 0x12, 0xd0, 0xc0, 0x90, 0x70, 0x80, 0xff], 5);
        $this->shouldWriteByte($this->addressOf('_old_l') + 5, 1);
        $this->shouldWriteByte($this->addressOf('_old_r') + 5, 1);
        // active logic inverts
        $this->writes($per, ~0xfffc1234, [0xd0, 0xc0, 0x10, -0x10, 0, 0x7f]);
    }

    public function test_triggers_under_off_threshold(): void
    {
        $per = $this->check(1, self::ANALOG, [0x00, 0xff, 0xa0, 0x00, 0, 0, 0, 0], 7);
        $this->shouldWriteByte($this->addressOf('_old_l') + 7, 0);
        $this->shouldWriteByte($this->addressOf('_old_r') + 7, 0);
        $this->writes($per, 0xffffff00, [0xa0, 0x00, -0x80, -0x80, -0x80, -0x80]);
    }

    public function test_triggers_between_thresholds_keep_their_state(): void
    {
        $this->initUint8($this->addressOf('_old_l') + 2, 1);
        $this->initUint8($this->addressOf('_old_r') + 2, 0);
        $per = $this->check(1, self::ANALOG, [0xff, 0xff, 0xb0, 0xb0, 0, 0, 0, 0], 2);
        $this->writes($per, 0xfffdffff, [0xb0, 0xb0, -0x80, -0x80, -0x80, -0x80]);
    }

    public function test_triggers_between_thresholds_released(): void
    {
        $this->initUint8($this->addressOf('_old_l') + 2, 0);
        $this->initUint8($this->addressOf('_old_r') + 2, 1);
        $per = $this->check(1, self::ANALOG, [0xff, 0xff, 0xb0, 0xb0, 0, 0, 0, 0], 2);
        $this->writes($per, 0xfffeffff, [0xb0, 0xb0, -0x80, -0x80, -0x80, -0x80]);
    }

    public function test_unsupported_axes_read_zero(): void
    {
        $per = $this->check(1, 0, [0xff, 0xff, 0xff, 0xff, 1, 2, 3, 4], 0);
        $this->shouldWriteByte($this->addressOf('_old_l'), 1);
        $this->shouldWriteByte($this->addressOf('_old_r'), 1);
        $this->writes($per, 0xfffcffff, [0, 0, 0, 0, 0, 0]);
    }

    private function check(int $logic, int $support, array $data, int $num): int
    {
        $this->initUint32($this->addressOf('_pdgLogic'), $logic);
        $this->initUint8($this->addressOf('_pdgThOn'), 0xc0);
        $this->initUint8($this->addressOf('_pdgThOff'), 0xa0);
        $recv = $this->alloc(16);
        foreach ($data as $i => $byte) {
            $this->initUint8($recv + 8 + $i, $byte);
        }
        $dm = $this->alloc(16);
        $this->initUint32($dm + 8, $recv);
        $per = $this->alloc(52);
        $this->initUint32($per + 4, $support);

        $this->call('__pd_peripheral_set_data')->with($per, $dm, $num);

        return $per;
    }

    /** on, then r, l, x1, y1, x2, y2 */
    private function writes(int $per, int $on, array $axes): void
    {
        $this->shouldWriteLong($per + 8, $on & 0xffffffff);
        foreach ($axes as $i => $value) {
            $this->shouldWriteWord($per + 24 + $i * 2, $value & 0xffff);
        }
    }
};
