<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_initializes(): void
    {
        $this->setSize('__mp_SemaphoreAddress', 4);
        $this->setSize('_mpdrv_init_ex', 4);
        $semaphore = $this->addressOf('__mp_SemaphoreAddress');
        $this->initUint32($semaphore, 0x0c0c4fa8);
        $devmap = $this->alloc(8);
        $recv = $this->alloc(8);
        $send = $this->alloc(0x800);

        $this->call('_kdInitSystemEx')->with($devmap, $recv, $send, 2);

        $this->shouldWriteLong($semaphore, 0xac0c4fa8);
        $this->shouldCall('_init_sub');
        $this->shouldCall('_mpdrv_init_ex')->with($devmap, $recv, $send, 2)->andReturn(0);
        $this->shouldCall('_copy_device');
        $this->shouldWriteLong($this->addressOf('_kdgInitialized'), 1);
        $this->shouldReturn(0);
    }
};
