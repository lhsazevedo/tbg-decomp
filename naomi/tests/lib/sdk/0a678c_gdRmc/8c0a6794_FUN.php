<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_busy_fails(): void
    {
        $dst = $this->alloc(4);
        $src = $this->alloc(4);

        $this->call('_FUN_8c0a6794')->with($dst, $src);

        $this->shouldCall('_FUN_8c04be5c')->andReturn(1);
        $this->shouldReturn(-1 & 0xffffffff);
    }

    public function test_copies_the_word(): void
    {
        $dst = $this->alloc(4);
        $src = $this->alloc(4);
        $this->initUint32($src, 0x1234);

        $this->call('_FUN_8c0a6794')->with($dst, $src);

        $this->shouldCall('_FUN_8c04be5c')->andReturn(0);
        $this->shouldWriteLong($dst, 0x1234);
        $this->shouldCall('_FUN_8c04be6a');
        $this->shouldReturn(0);
    }
};
