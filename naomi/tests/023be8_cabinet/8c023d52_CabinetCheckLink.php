<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function errors(int $node): int
    {
        return $this->addressOf('_var_statusErrors_8c2604e4') + $node * 0x20;
    }

    public function test_counts_frames(): void
    {
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 1);
        $this->initUint32($this->addressOf('_var_linkCheckTimer_8c1742e4'), 1799);

        $this->call('_CabinetCheckLink_8c023d52');

        $this->shouldWriteLongTo('_var_linkCheckTimer_8c1742e4', 1800);
    }

    public function test_every_1800_frames_the_errors_show_the_error_screen(): void
    {
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 1);
        $this->initUint32($this->addressOf('_var_linkCheckTimer_8c1742e4'), 1800);
        for ($i = 0; $i < 8; $i++) {
            $this->initUint32($this->errors(1) + $i * 4, $i === 5 ? 361 : 360);
        }

        $this->call('_CabinetCheckLink_8c023d52');

        $this->shouldWriteLongTo('_var_linkCheckTimer_8c1742e4', 1801);
        $this->shouldWriteLongTo('_var_linkCheckTimer_8c1742e4', 0);
        $this->shouldCall('_showIoError_8c023d9c')->with(3);
    }

    public function test_up_to_360_errors_are_fine(): void
    {
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 1);
        $this->initUint32($this->addressOf('_var_linkCheckTimer_8c1742e4'), 1800);
        for ($i = 0; $i < 8; $i++) {
            $this->initUint32($this->errors(1) + $i * 4, 360);
        }

        $this->call('_CabinetCheckLink_8c023d52');

        $this->shouldWriteLongTo('_var_linkCheckTimer_8c1742e4', 1801);
        $this->shouldWriteLongTo('_var_linkCheckTimer_8c1742e4', 0);
    }
};
