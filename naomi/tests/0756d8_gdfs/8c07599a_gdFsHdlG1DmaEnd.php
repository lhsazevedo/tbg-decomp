<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_passes_the_working_handles_callback(): void
    {
        $wk = $this->alloc(0x1080);
        $hn = $this->alloc(84);
        $this->initUint32($wk + 28, $hn);
        $this->initUint32($hn + 44, 0x8c301000);
        $this->initUint32($hn + 48, 0x8c302000);

        $this->call('_gdFsHdlG1DmaEnd')->with($wk);

        $this->shouldCall('_FUN_8c0a69e2')->with(0x8c301000, 0x8c302000);
    }

    public function test_handle_without_a_callback(): void
    {
        $wk = $this->alloc(0x1080);
        $hn = $this->alloc(84);
        $this->initUint32($wk + 28, $hn);
        $this->initUint32($hn + 44, 0);

        $this->call('_gdFsHdlG1DmaEnd')->with($wk);

        $this->shouldCall('_FUN_8c0a69e2')->with(0, 0);
    }

    public function test_no_working_handle(): void
    {
        $wk = $this->alloc(0x1080);
        $this->initUint32($wk + 28, 0);

        $this->call('_gdFsHdlG1DmaEnd')->with($wk);

        $this->shouldCall('_FUN_8c0a69e2')->with(0, 0);
    }
};
