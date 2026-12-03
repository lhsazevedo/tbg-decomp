<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const G2DMA = 0x8c300000;

    private int $wrk;
    private int $handle;

    private function resolveSymbols(int $size = 0x400): void
    {
        $this->wrk = $this->alloc(0x80);
        $this->setSize('_sdgWrkPtr', 4);
        $this->initUint32($this->addressOf('_sdgWrkPtr'), $this->wrk);
        $this->initUint32($this->wrk + 0x58, 3);
        $this->initUint32($this->wrk + 0x60, self::G2DMA);
        $this->setSize('_sdgG2LibResult', 4);
        $this->handle = $this->alloc(0x40);
        $this->initUint32($this->handle + 0x1c, 0x8c200000);
        $this->initUint32($this->handle + 0x20, $size);
    }

    private function shouldFail(int $err): void
    {
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_FUN_8c0c1fbc'), $err);
        $this->shouldReturn($err);
    }

    private function shouldStart(int $setPrmResult, int $triggerResult): void
    {
        $result = $this->addressOf('_sdgG2LibResult');
        $this->shouldWriteLong($result, 0);
        $this->shouldWriteLong($this->handle + 8, 0);
        $this->shouldCall('_syG2DmaSetPrm')->with(
            self::G2DMA,
            0xa0801000,
            0x8c200000,
            0x400,
            0,
            1,
            1,
            $this->addressOf('_sdMemBlkEndTransferHandller'),
            $this->handle,
        )->andReturn($setPrmResult);
        $this->shouldWriteLong($result, $setPrmResult);
        if ($setPrmResult) {
            $this->shouldCall('_FUN_8c0c2098');
        }
        $this->shouldWriteLong($this->wrk + 0x64, $this->handle);
        $this->shouldWriteLong($this->wrk + 0x58, 4);
        $this->shouldCall('_syG2DmaTrigger')->with(self::G2DMA, 0)->andReturn($triggerResult);
        $this->shouldWriteLong($result, $triggerResult);
        if ($triggerResult) {
            $this->shouldCall('_FUN_8c0c2098');
        }
        $this->shouldWriteLong($this->wrk + 0x64, $this->handle);
    }

    public function test_reports_a_bad_handle(): void
    {
        $this->resolveSymbols();

        $this->call('_FUN_8c0c1fbc')->with($this->handle, 0x1000);

        $this->shouldCall('_sdMemBlkCheck')->with($this->handle)->andReturn(0x07000103);
        $this->shouldFail(0x07000103);
    }

    public function test_refuses_a_size_not_a_multiple_of_32(): void
    {
        $this->resolveSymbols(0x410);

        $this->call('_FUN_8c0c1fbc')->with($this->handle, 0x1000);

        $this->shouldCall('_sdMemBlkCheck')->with($this->handle)->andReturn(0);
        $this->shouldFail(0x03000002);
    }

    public function test_starts_the_dma(): void
    {
        $this->resolveSymbols();

        $this->call('_FUN_8c0c1fbc')->with($this->handle, 0x1000);

        $this->shouldCall('_sdMemBlkCheck')->with($this->handle)->andReturn(0);
        $this->shouldStart(0, 0);
        $this->shouldReturn(0);
    }

    public function test_counts_g2_errors_and_goes_on(): void
    {
        $this->resolveSymbols();

        $this->call('_FUN_8c0c1fbc')->with($this->handle, 0x1000);

        $this->shouldCall('_sdMemBlkCheck')->with($this->handle)->andReturn(0);
        $this->shouldStart(0x00090180, 0x00090102);
        $this->shouldReturn(0);
    }
};
