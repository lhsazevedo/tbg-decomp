<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $buffer = 0x00c0ff00;

    private function intro(int $kind, int $buffer): int
    {
        foreach (['_RouteGetLatch_8c01432a', '_AsqFreeQueues_8c011f7e', '_var_8c173cb4', '_var_8c173cac',
            '_syFree', '_syMalloc', '_CartWriteRam_8c0474c4', '_CartReadDecrypted_8c047508',
            '_SndMidiResetFxAndPlay_8c010846', '_init_8c058a1c'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $this->initUint32($this->addressOf('_var_8c173cb4'), $buffer);
        $intro = $this->alloc(0x24);
        $this->initUint32($intro + 0x0c, $kind);
        $this->initUint32($intro + 0x10, 0);
        return $intro;
    }

    private function shouldStart(int $intro): void
    {
        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
        $this->shouldCall('_AsqFreeQueues_8c011f7e');
        $this->shouldWriteLong($intro + 0x10, 1);
        $this->shouldWriteLong($intro + 0x14, 0);
        $this->shouldWriteLong($intro + 0x18, 210);
    }

    private function fillBuffer(int $sum): void
    {
        for ($i = 0; $i < 32; $i++) {
            $this->initUint8($this->buffer + $i, $i * 7);
        }
        $this->initUint32($this->buffer + 32, $sum);
    }

    public function test_loading(): void
    {
        $intro = $this->intro(0, 0);

        $this->call('_introLoading_8c02a588')->with($intro);

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
        $this->shouldReturn(0);
    }

    public function test_kind_1_reads_the_block(): void
    {
        $intro = $this->intro(1, 0x00c0fe00);
        $buffer = $this->addressOf('_var_8c173cb4');

        $this->call('_introLoading_8c02a588')->with($intro);

        $this->shouldStart($intro);
        $this->shouldCall('_syFree')->with(0x00c0fe00);
        $this->shouldWriteLong($buffer, 0);
        $this->shouldCall('_syMalloc')->with(36)->andReturn($this->buffer);
        $this->shouldWriteLong($buffer, $this->buffer);
        $this->shouldCall('_CartWriteRam_8c0474c4')->with(0x2000000, $this->addressOf('_init_8c058a1c'), 40);
        $this->shouldCall('_CartReadDecrypted_8c047508')->with(0x2000000, $this->buffer, 36, 0x4891);
        $this->shouldCall('_SndMidiResetFxAndPlay_8c010846')->with(0, 6);
        $this->shouldWriteLong($intro + 0x18, 300);
        $this->shouldReturn(0);
    }

    public function test_kind_1_without_a_block(): void
    {
        $intro = $this->intro(1, 0);
        $buffer = $this->addressOf('_var_8c173cb4');

        $this->call('_introLoading_8c02a588')->with($intro);

        $this->shouldStart($intro);
        $this->shouldCall('_syMalloc')->with(36)->andReturn($this->buffer);
        $this->shouldWriteLong($buffer, $this->buffer);
        $this->shouldCall('_CartWriteRam_8c0474c4')->with(0x2000000, $this->addressOf('_init_8c058a1c'), 40);
        $this->shouldCall('_CartReadDecrypted_8c047508')->with(0x2000000, $this->buffer, 36, 0x4891);
        $this->shouldCall('_SndMidiResetFxAndPlay_8c010846')->with(0, 6);
        $this->shouldWriteLong($intro + 0x18, 300);
        $this->shouldReturn(0);
    }

    public function test_kind_2(): void
    {
        $intro = $this->intro(2, 0);

        $this->call('_introLoading_8c02a588')->with($intro);

        $this->shouldStart($intro);
        $this->shouldCall('_SndMidiResetFxAndPlay_8c010846')->with(0, 5);
        $this->shouldWriteLong($intro + 0x18, 600);
        $this->shouldReturn(0);
    }

    public function test_kind_0_checks_the_block(): void
    {
        $intro = $this->intro(0, $this->buffer);
        // 7 * (0 + 1 + ... + 31)
        $this->fillBuffer(3472);

        $this->call('_introLoading_8c02a588')->with($intro);

        $this->shouldStart($intro);
        $this->shouldCall('_syFree')->with($this->buffer);
        $this->shouldWriteLong($this->addressOf('_var_8c173cb4'), 0);
        $this->shouldReturn(0);
    }

    public function test_kind_0_flags_a_bad_block(): void
    {
        $intro = $this->intro(0, $this->buffer);
        $this->fillBuffer(3471);

        $this->call('_introLoading_8c02a588')->with($intro);

        $this->shouldStart($intro);
        $this->shouldWriteLong($this->addressOf('_var_8c173cac'), 1);
        $this->shouldCall('_syFree')->with($this->buffer);
        $this->shouldWriteLong($this->addressOf('_var_8c173cb4'), 0);
        $this->shouldReturn(0);
    }

    public function test_kind_0_without_a_block(): void
    {
        $intro = $this->intro(0, 0);

        $this->call('_introLoading_8c02a588')->with($intro);

        $this->shouldStart($intro);
        $this->shouldReturn(0);
    }
};
