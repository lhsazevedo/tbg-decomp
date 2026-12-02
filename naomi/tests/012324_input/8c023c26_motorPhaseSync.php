<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_the_echo_moves_to_the_start(): void
    {
        $link = $this->alloc(0x0c);
        $this->initUint8($link + 10, 4);

        $this->call('_motorPhaseSync_8c023c26')->with($link, 0xf0);

        $this->shouldWriteByte($link + 10, 5);
        $this->shouldWriteLong($link + 4, 3);
        $this->shouldWriteByte($link + 10, 0);
        $this->shouldCall('_CabinetMotorSend_8c024554')->with(0x3f);
    }

    public function test_sends_the_sync_until_echoed(): void
    {
        $link = $this->alloc(0x0c);
        $this->initUint8($link + 10, 0);

        $this->call('_motorPhaseSync_8c023c26')->with($link, 0x12);

        $this->shouldWriteByte($link + 10, 1);
        $this->shouldCall('_CabinetMotorSend_8c024554')->with(-0x10);
    }

    public function test_the_thirtieth_try_fails(): void
    {
        $link = $this->alloc(0x0c);
        $this->initUint8($link + 10, 29);

        $this->call('_motorPhaseSync_8c023c26')->with($link, 0x12);

        $this->shouldWriteByte($link + 10, 30);
        $this->shouldWriteByte($link + 8, 0x12);
        $this->shouldWriteByte($link + 9, 0xf0);
        $this->shouldWriteLong($link + 4, 4);
    }
};
