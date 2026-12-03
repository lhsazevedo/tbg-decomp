<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const MMUCR = 0xff000010;
    private const PAGESIZE_1M = 4;

    public function test_mmu_off_maps_nothing(): void
    {
        $this->initUint32(self::MMUCR, 0xfffffffe);

        $this->call('_sySqInit');
    }

    public function test_mmu_on_maps_ram_and_the_ta_fifo_in_1m_pages(): void
    {
        $this->setSize('_syMmuAddEntry', 4);
        $this->initUint32(self::MMUCR, 1);

        $this->call('_sySqInit');

        $ram = $this->addressOf('_sygSqMmuWorkRAMEntry');
        for ($i = 0; $i < 16; $i++) {
            $this->shouldCall('_syMmuAddEntry')
                ->with(0x0c000000 + $i * 0x100000, 0xe0000000 + $i * 0x100000, self::PAGESIZE_1M)
                ->andReturn(0x10 + $i);
            $this->shouldWriteLong($ram + $i * 4, 0x10 + $i);
        }
        $poly = $this->addressOf('_sygSqMmuTAFIFO_POLYEntry');
        for ($i = 0; $i < 8; $i++) {
            $this->shouldCall('_syMmuAddEntry')
                ->with(0x10000000 + $i * 0x100000, 0xe1000000 + $i * 0x100000, self::PAGESIZE_1M)
                ->andReturn(0x20 + $i);
            $this->shouldWriteLong($poly + $i * 4, 0x20 + $i);
        }
        $this->shouldCall('_syMmuAddEntry')
            ->with(0x10800000, 0xe1800000, self::PAGESIZE_1M)
            ->andReturn(0x28);
        $this->shouldWriteLong($this->addressOf('_sygSqMmuTAFIFO_YUVEntry'), 0x28);
    }
};
