<?php

declare(strict_types=1);

// NAOMI_CHANGE_MOTOR_STATUS: the status byte is the inverse of bits 15-12 of
// the two I/O words (in: bits 0-3, out: bits 4-7).

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_does_nothing_while_busy()
    {
        $this->setUpLink(1, 0, 0);

        $this->call('_FUN_8c023ab8')->with($this->link());
    }

    public function test_a_trouble_code_moves_to_phase_1()
    {
        // ~0xe2 = 0x1d: in bits 15, 13, 12 (bits 0, 2, 3), out bit 15 (bit 4).
        $this->setUpLink(0, 0xb000, 0x8000);

        $this->call('_FUN_8c023ab8')->with($this->link());

        $this->shouldWriteByte($this->link() + 8, 0xe2);
        $this->shouldWriteLong($this->link() + 4, 1);
    }

    public function test_another_code_clears_the_retries()
    {
        // Every bit set: status 0x00, not a trouble code.
        $this->setUpLink(0, 0xf000, 0xf000);
        $this->initUint8($this->link() + 10, 5);

        $this->call('_FUN_8c023ab8')->with($this->link());

        $this->shouldWriteByte($this->link() + 8, 0x00);
        $this->shouldWriteByte($this->link() + 10, 0);
    }

    public function test_no_answer_counts_a_retry()
    {
        $this->setUpLink(0, 0, 0);
        $this->initUint8($this->link() + 10, 5);

        $this->call('_FUN_8c023ab8')->with($this->link());

        $this->shouldWriteByte($this->link() + 8, 0xff);
        $this->shouldWriteByte($this->link() + 10, 6);
    }

    public function test_the_31st_retry_moves_to_phase_2()
    {
        $this->setUpLink(0, 0, 0);
        $this->initUint8($this->link() + 10, 30);

        $this->call('_FUN_8c023ab8')->with($this->link());

        $this->shouldWriteByte($this->link() + 8, 0xff);
        $this->shouldWriteByte($this->link() + 10, 31);
        $this->shouldWriteLong($this->link(), 0);
        $this->shouldWriteLong($this->link() + 4, 2);
    }

    private function link(): int
    {
        return $this->addressOf('_var_motorLink_8c1742d8');
    }

    private function setUpLink(int $busy, int $in, int $out): void
    {
        $this->setSize('_var_motorLink_8c1742d8', 0x0c);
        $this->setSize('_var_outputs_8c174160', 4);
        $this->setSize('_var_switches_8c173d4e', 16);
        $this->initUint8($this->addressOf('_var_outputs_8c174160') + 2, $busy);
        $this->initUint16($this->addressOf('_var_switches_8c173d4e'), $in);
        $this->initUint16($this->addressOf('_var_switches_8c173d4e') + 8, $out);
        $this->initUint32($this->link(), 7);
        $this->initUint32($this->link() + 4, 0);
        $this->initUint8($this->link() + 10, 0);
    }
};
