<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_marks_received_and_releases_the_semaphore(): void
    {
        $this->setSize('__mp', 4);
        $this->setSize('__mp_SemaphoreAddress', 4);
        $mp = $this->alloc(0x10fc);
        $sem = $this->alloc(4);
        $this->initUint32($this->addressOf('__mp'), $mp);
        $this->initUint32($this->addressOf('__mp_SemaphoreAddress'), $sem);

        $this->call('_mpdrv_frame_recv_post');

        $this->shouldWriteLong($mp + 0xfc0, 1);
        $this->shouldWriteByte($sem, 0);
        $this->shouldReturn(0);
    }
};
