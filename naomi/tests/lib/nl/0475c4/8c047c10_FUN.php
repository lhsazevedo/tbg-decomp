<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function start(): void
    {
        $image = $this->addressOf('_var_8c2526e4');
        $a = $this->addressOf('_var_8c2526c0');
        $b = $this->addressOf('_var_8c2526d2');
        $this->initUint16($a, 0x1111);
        $this->initUint16($b, 0x2222);

        $this->call('_FUN_8c047c10');
        for ($i = 0; $i < 0x200; $i += 4) {
            $this->shouldWriteLong($image + $i, 0);
        }
        $this->shouldCall('_FUN_8c048a20');
        $this->shouldWriteLong($this->addressOf('_var_8c2526b8'), $a + 2);
        $this->shouldWriteLong($this->addressOf('_var_8c2526bc'), $a + 7);
    }

    private function sums(int $crcA, int $crcB): void
    {
        $this->shouldCall('_FUN_8c0475c4')->with($this->addressOf('_var_8c2526c0') + 2, 16)->andReturn($crcA);
        $this->shouldCall('_FUN_8c0475c4')->with($this->addressOf('_var_8c2526d2') + 2, 16)->andReturn($crcB);
    }

    public function test_both_good(): void
    {
        $this->start();
        $this->sums(0x1111, 0x2222);
        $this->shouldReturn(0);
    }

    public function test_b_bad(): void
    {
        $this->start();
        $this->sums(0x1111, 0x3333);
        $this->shouldCall('_FUN_8c047bb8');
        $this->shouldReturn(1);
    }

    public function test_a_bad(): void
    {
        $this->start();
        $this->sums(0x3333, 0x2222);
        $this->shouldCall('_FUN_8c047bde');
        $this->shouldReturn(2);
    }

    public function test_both_bad(): void
    {
        $this->start();
        $this->sums(0x3333, 0x3333);
        $this->shouldCall('_FUN_8c047b72');
        $this->shouldReturn(3);
    }
};
