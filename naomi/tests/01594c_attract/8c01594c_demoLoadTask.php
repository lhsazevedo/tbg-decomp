<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_DEMO_QUEUES: the queues are freed once the demo is unpacked.
return new class extends TestCase {
    public function test_unpacks_the_demo_and_frees_the_queues(): void
    {
        $buf = $this->alloc(5 * 4);
        $this->initUint32($buf + 0 * 4, 0xcafe0000);
        $this->initUint32($buf + 1 * 4, 0xcafe0001);
        $this->initUint32($buf + 2 * 4, 0xcafe0002);
        $this->initUint32($buf + 3 * 4, 0xcafe0003);
        $this->initUint32($this->addressOf('_var_demoBuf_8c1ba3c4'), $buf);
        $local = 0xffffe4;

        $this->call('_demoLoadTask_8c01594c')->with(0xbeba1337);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
        $this->shouldWriteTo('_var_currentCourse_8c1bb868', 0xcafe0001);
        $this->shouldWriteTo('_var_driveMode_8c1bb8c8', 0xcafe0002);
        $this->shouldWriteTo('_var_seed_8c157a64', 0xcafe0003);
        $this->shouldWriteLong($local, $this->addressOf('_var_demoBuffer_8c1bc828'));
        $this->shouldCall('_ReplayCodecInit_8c02f320');
        $this->shouldCall('_ReplayCodecUnpack_8c02fa14')->with($buf + 4 * 4, $local, 0xcafe0000);
        $this->shouldCall('_syFree')->with($buf);
        $this->shouldWriteLongTo('_var_demoBuf_8c1ba3c4', -1);
        $this->shouldCall('_AsqFreeQueues_8c011f7e');
        $this->shouldCall('_TaskUninstall_8c014b66')->with(0xbeba1337);
        $this->shouldCall('_GameStartSelectedCourse_8c01328c');
    }

    public function test_waits_for_the_latch(): void
    {
        $this->call('_demoLoadTask_8c01594c')->with(0xbeba1337);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
    }
};
