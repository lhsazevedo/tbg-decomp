<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function setDir(int $srcNum, int $dstMax): array
    {
        $wk = $this->alloc(0x1080);
        $src = $this->alloc(16 + 3 * 44);
        $dst = $this->alloc(16 + 3 * 44);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk + 16, $dst);
        $this->initUint32($src, $srcNum);
        $this->initUint32($src + 8, 0xb200);
        $this->initUint32($dst + 4, $dstMax);
        return [$src, $dst];
    }

    public function test_copies_the_entries(): void
    {
        [$src, $dst] = $this->setDir(2, 3);

        $this->call('_gdFsSetDirG')->with($src);

        $this->shouldWriteLong($dst + 8, 0xb200);
        for ($i = 0; $i < 2; $i++) {
            $this->shouldCall('_gdFsMemcpy')->with($src + 16 + $i * 44, $dst + 16 + $i * 44, 44);
        }
        $this->shouldWriteLong($dst, 2);
        $this->shouldReturn(0);
    }

    public function test_too_many_entries(): void
    {
        [$src, $dst] = $this->setDir(3, 1);

        $this->call('_gdFsSetDirG')->with($src);

        $this->shouldWriteLong($dst + 8, 0xb200);
        $this->shouldCall('_gdFsMemcpy')->with($src + 16, $dst + 16, 44);
        $this->shouldWriteLong($dst, 1);
        $this->shouldReturn(-12 & 0xffffffff);
    }
};
