<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $conf;

    private function settings(int $max, int $num): void
    {
        $this->conf = $this->addressOf('_var_8c252920');

        $this->call('_nlaCreditConfForce')->with($max, 2, 1, $num, 4, 5, 6, 7, 8, 9);
        $this->shouldWriteLong($this->conf, $max);
        $this->shouldWriteLong($this->conf + 0x04, 2);
        $this->shouldWriteLong($this->conf + 0x08, 1);
        $this->shouldWriteLong($this->conf + 0x10, $num);
        $this->shouldWriteLong($this->conf + 0x14, 8);
        $this->shouldWriteLong($this->conf + 0x18, 9);
        for ($i = 2; $i < 8; $i++) {
            $this->shouldWriteLong($this->conf + 0x14 + $i * 4, 1);
        }
    }

    private function ownRates(): void
    {
        $this->shouldWriteLong($this->conf + 0x40, 7);
        $this->shouldWriteLong($this->conf + 0x34, 4);
        $this->shouldWriteLong($this->conf + 0x38, 5);
        $this->shouldWriteLong($this->conf + 0x3c, 6);
    }

    public function test_a_coin_setting_takes_the_boot_roms_rates(): void
    {
        $rates = $this->alloc(4);
        foreach ([0x81, 2, 3, 4] as $i => $byte) {
            $this->initUint8($rates + $i, $byte);
        }
        $this->settings(9, 5);
        $this->shouldCall('_FUN_8c047f84')->with(5)->andReturn($rates);
        $this->shouldWriteLong($this->conf + 0x40, 0x81);
        $this->shouldWriteLong($this->conf + 0x34, 2);
        $this->shouldWriteLong($this->conf + 0x38, 3);
        $this->shouldWriteLong($this->conf + 0x3c, 4);
        $this->shouldCall('_FUN_8c047f74')->with($this->conf)->andReturn(3);
        $this->shouldReturn(3);
    }

    public function test_setting_27_applies_and_saves_its_own_rates(): void
    {
        $this->initUint32($this->addressOf('_var_8c2526bc'), 0x8c123400);
        $this->initUint32($this->addressOf('_var_8c25355c'), 6);
        $this->settings(9, 27);
        $this->ownRates();
        $this->shouldCall('_FUN_8c047f74')->with($this->conf)->andReturn(0);
        $this->shouldWriteLong($this->conf, 9);
        $this->shouldCall('_FUN_8c048c74')->with($this->conf, 0x8c123400);
        $this->shouldCall('_FUN_8c047ca0');
        $this->shouldCall('_nlaInitCreditData')->with(
            $this->conf,
            $this->addressOf('_var_8c252964'),
            $this->addressOf('_var_8c252a58'),
            $this->addressOf('_var_8c252a40')
        );
        $this->shouldCall('_nlaCredirServiceModeChange')->with(6);
        $this->shouldReturn(0);
    }

    public function test_refuses_more_than_999_credits(): void
    {
        $this->settings(1000, 27);
        $this->ownRates();
        $this->shouldCall('_FUN_8c047f74')->with($this->conf)->andReturn(0);
        $this->shouldWriteLong($this->conf, 1000);
        $this->shouldReturn(1);
    }

    public function test_refuses_no_credits(): void
    {
        $this->settings(0, 27);
        $this->ownRates();
        $this->shouldCall('_FUN_8c047f74')->with($this->conf)->andReturn(0);
        $this->shouldWriteLong($this->conf, 0);
        $this->shouldReturn(1);
    }
};
