<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

// NAOMI_CHANGE_SOUND_LOADS_OWN_FILES.
return new class extends TestCase {
    private const MEMBLK_LOCAL = 0xffffe0;
    private const FSIZE_LOCAL = 0xffffe4;

    public function test_kind_0_starts_the_driver()
    {
        $this->loads(0, '_sdDrvInit');
    }

    public function test_kind_1_downloads_a_bank()
    {
        $this->loads(1, '_sdMultiUnitDownload');
    }

    public function test_other_kinds_only_load()
    {
        $this->loads(2, null);
    }

    public function test_fails_when_the_file_does_not_open()
    {
        $fname = $this->allocString('bus.mlt');

        $this->call('_loadSoundFile_8c0215d2')->with($fname, 1);

        $this->shouldCall('_gdFsOpen')->with($fname, 0)->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_fails_when_the_buffer_does_not_allocate()
    {
        $fname = $this->allocString('bus.mlt');

        $this->call('_loadSoundFile_8c0215d2')->with($fname, 1);

        $this->openAndSize($fname);
        $this->shouldCall('_syMalloc')->with(4096)->andReturn(0);
        $this->shouldReturn(0);
    }

    private function openAndSize(int $fname): void
    {
        $this->shouldCall('_gdFsOpen')->with($fname, 0)->andReturn(0xf5f50000);
        $fsize = self::FSIZE_LOCAL;
        $this->shouldCall('_gdFsGetFileSize')
            ->with(0xf5f50000, self::FSIZE_LOCAL)
            ->do(function () use ($fsize) {
                $this->writeUInt32($fsize, 0, U32::of(3000));
            });
        $this->shouldCall('_unusedSectorAlign_8c0104bc')->with(3000)->andReturn(4096);
    }

    private function loads(int $kind, ?string $use): void
    {
        $fname = $this->allocString('manatee.drv');

        $this->call('_loadSoundFile_8c0215d2')->with($fname, $kind);

        $this->openAndSize($fname);
        $this->shouldCall('_syMalloc')->with(4096)->andReturn(0xdada0000);
        $this->shouldCall('_gdFsRead')->with(0xf5f50000, 2, 0xdada0000);
        $this->shouldCall('_gdFsClose')->with(0xf5f50000);
        $memblk = self::MEMBLK_LOCAL;
        $this->shouldCall('_sdMemBlkCreate')
            ->with(self::MEMBLK_LOCAL)
            ->do(function () use ($memblk) {
                $this->writeUInt32($memblk, 0, U32::of(0xb10c0000));
            });
        $this->shouldCall('_sdMemBlkSetPrm')->with(0xb10c0000, 0xdada0000, 3000, 0, 0);
        if ($use !== null) {
            $this->shouldCall($use)->with(0xb10c0000);
        }
        $this->shouldCall('_sdMemBlkDestroy')->with(0xb10c0000);
        $this->shouldCall('_syFree')->with(0xdada0000);
        $this->shouldReturn(1);
    }
};
