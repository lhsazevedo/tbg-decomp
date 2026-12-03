<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_initializes(): void
    {
        $this->setSize('__mp_SemaphoreAddress', 4);
        $this->setSize('_mpdrv_init', 4);
        $semaphore = $this->addressOf('__mp_SemaphoreAddress');
        $this->initUint32($semaphore, 0x0c0c4fa8);
        $recv = $this->alloc(0xc000);
        $send = $this->alloc(0xc000);

        $this->call('_kdInitSystem')->with($recv, $send);

        $this->shouldWriteLong($semaphore, 0xac0c4fa8);
        $this->shouldCall('_init_sub');
        $this->shouldCall('_mpdrv_init')->with($send, 0xc000, $recv, 0xc000)->andReturn(0);
        $this->shouldCall('_copy_device');
        $this->shouldWriteLong($this->addressOf('_kdgInitialized'), 1);
        $this->shouldReturn(0);
    }
};
