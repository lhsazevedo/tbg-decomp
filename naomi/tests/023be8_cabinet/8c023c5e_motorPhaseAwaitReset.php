<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function shouldMoveToSync(int $status): void
    {
        $link = $this->alloc(0x0c);

        $this->call('_motorPhaseAwaitReset_8c023c5e')->with($link, $status);

        $this->shouldWriteByte($link + 8, $status);
        $this->shouldWriteLong($link + 4, 2);
    }

    public function test_ff_moves_to_the_sync(): void
    {
        $this->shouldMoveToSync(0xff);
    }

    public function test_bit_4_moves_to_the_sync(): void
    {
        $this->shouldMoveToSync(0x10);
    }

    public function test_bit_3_moves_to_the_sync(): void
    {
        $this->shouldMoveToSync(0x08);
    }

    public function test_resends_the_reset_otherwise(): void
    {
        $link = $this->alloc(0x0c);

        $this->call('_motorPhaseAwaitReset_8c023c5e')->with($link, 0x27);

        $this->shouldCall('_CabinetMotorSend_8c024554')->with(-0x0f);
    }
};
