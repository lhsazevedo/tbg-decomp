<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// mpdrv_init_globals is mocked: the context keeps the fields seeded here.
return new class extends TestCase {
    private int $mp;
    private int $regs;

    private function resolveSymbols(): void
    {
        $this->setSize('__mp', 4);
        $this->setSize('__mp_Context', 0x10fc);
        $this->setSize('__mp_RootDeviceNo', 16);
        $this->setSize('_mpdrv_init_globals', 4);
        $this->setSize('_mpdrv_set_dreq_ns', 4);
        $this->setSize('_mpdrv_set_end_ns', 4);
        $this->mp = $this->addressOf('__mp_Context');
        $this->regs = $this->alloc(0x100);
        foreach ([0, 6, 12, 18] as $port => $dev) {
            $this->initUint32($this->addressOf('__mp_RootDeviceNo') + $port * 4, $dev);
        }
        $this->initUint32($this->mp + 0x10f4, $this->regs);
        $this->initUint32($this->mp + 0x10c0, 0xc3500000);
        $this->initUint32($this->mp + 0x10d0, 0x200);
    }

    private function initDevEnable(array $enabled): void
    {
        foreach ([0, 6, 12, 18] as $i => $dev) {
            $this->initUint8($this->mp + 0xf90 + $dev, $enabled[$i]);
        }
    }

    public function test_aligns_buffers_and_requests_enabled_root_devices(): void
    {
        $this->resolveSymbols();
        $this->initDevEnable([0x72, 0, 0x72, 0]);

        $this->call('_mpdrv_init')->with(0x0c200010, 0x800, 0x0c300000, 0x800);

        $this->shouldWriteLong($this->addressOf('__mp'), $this->mp);
        $this->shouldWriteLong($this->mp + 0xfc4, 0x0c200010);
        $this->shouldWriteLong($this->mp + 0xfc8, 0x0c300000);
        $this->shouldWriteLong($this->mp + 0xfc4, 0x0c200030);
        $this->shouldWriteLong($this->mp + 0xfc4, 0x0c200020);
        $this->shouldWriteLong($this->mp + 0xfc4, 0xac200020);
        $this->shouldWriteLong($this->mp + 0xfc8, 0xac300000);
        $this->shouldCall('_mpdrv_init_globals');
        $this->shouldCall('_mpdrv_set_dreq_ns')->with(0);
        $this->shouldCall('_mpdrv_set_dreq_ns')->with(12);
        $this->shouldCall('_mpdrv_set_end_ns');
        $this->shouldWriteLong($this->mp + 0xfc0, 1);
        $this->shouldWriteLong($this->regs + 0x8c, 0x615540ff);
        $this->shouldWriteLong($this->regs + 0x10, 0);
        $this->shouldWriteLong($this->regs + 0x80, 0xc3500200);
        $this->shouldWriteLong($this->regs + 0x14, 1);
        $this->shouldReturn(0);
    }
};
