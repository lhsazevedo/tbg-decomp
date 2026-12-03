<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_active_logic(): void
    {
        $this->check(0, 0, -1, 0, 0);
    }

    public function test_negative_logic(): void
    {
        $this->check(1, -1, 0, -1, -1);
    }

    private function check(int $logic, int $on, int $off, int $press, int $release): void
    {
        $per = $this->alloc(52);
        $this->initUint32($this->addressOf('_pdgLogic'), $logic);

        $this->call('__pd_peripheral_set_null')->with($per);

        $this->shouldWriteLong($per, 0);
        $this->shouldWriteLong($per + 4, 0);
        $this->shouldWriteLong($per + 8, $on & 0xffffffff);
        $this->shouldWriteLong($per + 12, $off & 0xffffffff);
        $this->shouldWriteLong($per + 16, $press & 0xffffffff);
        $this->shouldWriteLong($per + 20, $release & 0xffffffff);
        // r, l, y2, x2, y1, x1
        foreach ([24, 26, 34, 32, 30, 28] as $offset) {
            $this->shouldWriteWord($per + $offset, 0);
        }
        $this->shouldWriteLong($per + 40, 0);
        $this->shouldWriteLong($per + 36, $this->addressOf('__pd_devname_null'));
    }
};
