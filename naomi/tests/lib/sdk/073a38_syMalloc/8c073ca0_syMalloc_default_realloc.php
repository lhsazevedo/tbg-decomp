<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// The old block's free() is mocked: each test's free list is the one free()
// would have left.
return new class extends TestCase {
    /* Free list: a alone, the rover at a */
    private function given(int $a, int $size): void
    {
        $this->setSize('__quick_evn_mvn', 4);
        $this->initUint32($this->addressOf('_sygMallocFreep'), $a);
        $this->initUint32($a, $a);
        $this->initUint32($a + 4, $size);
    }

    /* One Header copied (__quick_evn_mvn: R0 bytes from @R2 to @R1) */
    private function shouldCopy(int $dst, int $src): void
    {
        $this->shouldCall('__quick_evn_mvn')->do(function () use ($dst, $src) {
            $got = [$this->registers[1]->value, $this->registers[2]->value, $this->registers[0]->value];
            if ($got !== [$dst, $src, 32]) {
                throw new \RuntimeException(sprintf('copy %08x <- %08x (%d)', ...$got));
            }
        });
    }

    public function test_moved_down(): void
    {
        $heap = $this->alloc(0x400);
        $a = $heap;
        $old = $heap + 0x200;
        $this->given($a, 3);
        $this->initUint32($old + 4, 2);

        // 64 bytes: 3 Headers; the old block's 2 (header included) are copied
        $this->call('_syMalloc_default_realloc')->with($old + 32, 64);

        $this->shouldCall('_free')->with($old + 32);
        $this->shouldWriteLong($a, $a);
        $this->shouldCopy($a + 32, $old + 32);
        $this->shouldCopy($a + 64, $old + 64);
        $this->shouldWriteLong($a + 4, 3);
        $this->shouldWriteLongTo('_sygMallocFreep', $a);
        $this->shouldReturn($a + 32);
    }

    public function test_moved_up(): void
    {
        $heap = $this->alloc(0x400);
        $old = $heap + 0x40;
        $a = $heap + 0x100;
        $this->given($a, 10);
        $this->initUint32($old + 4, 4);

        // Sega's backward copy starts from the old data's start, going down
        $this->call('_syMalloc_default_realloc')->with($old + 32, 64);

        $this->shouldCall('_free')->with($old + 32);
        $new = $a + 7 * 32;
        $this->shouldWriteLong($a + 4, 7);
        $this->shouldCopy($new + 32 + 3 * 32, $old + 32);
        $this->shouldCopy($new + 32 + 2 * 32, $old);
        $this->shouldCopy($new + 32 + 1 * 32, $old - 32);
        $this->shouldWriteLong($new + 4, 3);
        $this->shouldWriteLongTo('_sygMallocFreep', $a);
        $this->shouldReturn($new + 32);
    }

    public function test_same_place(): void
    {
        $heap = $this->alloc(0x400);
        $a = $heap;
        $this->given($a, 3);

        $this->call('_syMalloc_default_realloc')->with($a + 32, 64);

        $this->shouldCall('_free')->with($a + 32);
        $this->shouldWriteLong($a, $a);
        $this->shouldWriteLong($a + 4, 3);
        $this->shouldWriteLongTo('_sygMallocFreep', $a);
        $this->shouldReturn($a + 32);
    }

    public function test_none_big_enough(): void
    {
        $heap = $this->alloc(0x400);
        $a = $heap;
        $old = $heap + 0x200;
        $this->given($a, 2);
        $this->initUint32($old + 4, 2);

        $this->call('_syMalloc_default_realloc')->with($old + 32, 64);

        $this->shouldCall('_free')->with($old + 32);
        $this->shouldReturn(0);
    }
};
