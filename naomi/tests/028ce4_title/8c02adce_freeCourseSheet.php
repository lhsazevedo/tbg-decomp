<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_frees_all_three(): void
    {
        $sheet = $this->alloc(0x0c);
        $this->initUint32($sheet + 0x00, 0xcafe0000);
        $this->initUint32($sheet + 0x04, 0xcafe0004);
        $this->initUint32($sheet + 0x08, 0xcafe0008);

        $this->call('_freeCourseSheet_8c02adce')->with($sheet);

        $this->shouldCall('_njReleaseTexture')->with(0xcafe0004);
        $this->shouldCall('_syFree')->with(0xcafe0004);
        $this->shouldWriteLong($sheet + 0x04, 0);
        $this->shouldCall('_syFree')->with(0xcafe0008);
        $this->shouldWriteLong($sheet + 0x08, 0);
        $this->shouldCall('_syFree')->with(0xcafe0000);
        $this->shouldWriteLong($sheet + 0x00, 0);
    }

    public function test_skips_the_null_ones(): void
    {
        $sheet = $this->alloc(0x0c);
        $this->initUint32($sheet + 0x00, 0);
        $this->initUint32($sheet + 0x04, 0);
        $this->initUint32($sheet + 0x08, 0xcafe0008);

        $this->call('_freeCourseSheet_8c02adce')->with($sheet);

        $this->shouldCall('_njReleaseTexture')->with(0);
        $this->shouldCall('_syFree')->with(0xcafe0008);
        $this->shouldWriteLong($sheet + 0x08, 0);
    }
};
