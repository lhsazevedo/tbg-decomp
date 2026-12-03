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
        $this->initUint32($this->mp + 0x10d0, 0x100);
    }

    /** The writes of ALIGN_32BYTE on a context field holding $value; returns the aligned value. */
    private function shouldAlign(int $offset, int $value): int
    {
        if ($value & 31) {
            $this->shouldWriteLong($this->mp + $offset, $value + 32);
            $value = ($value + 32) & ~31;
            $this->shouldWriteLong($this->mp + $offset, $value);
        }
        return $value;
    }

    public function test_maps_receive_buffers_per_device(): void
    {
        $this->resolveSymbols();
        $devmap = $this->alloc(8);
        $recvbuf = $this->alloc(8);
        $this->initUint32($devmap, 6);
        $this->initUint32($devmap + 4, 7);
        $this->initUint32($recvbuf, 0x0c400004);
        $this->initUint32($recvbuf + 4, 0x0c500000);

        $this->call('_mpdrv_init_ex')->with($devmap, $recvbuf, 0x0c600010, 2);

        $this->shouldWriteLong($this->addressOf('__mp'), $this->mp);
        $this->shouldWriteLong($this->mp + 0xfc4, 0x0c600010);
        $this->shouldWriteLong($this->mp + 0xfc8, $recvbuf);
        $send = $this->shouldAlign(0xfc4, 0x0c600010);
        $recv = $this->shouldAlign(0xfc8, $recvbuf);
        $this->shouldWriteLong($this->mp + 0xfc4, $send | 0xa0000000);
        $this->shouldWriteLong($this->mp + 0xfc8, $recv | 0xa0000000);
        $this->shouldCall('_mpdrv_init_globals');
        for ($i = 0; $i < 24; $i++) {
            $this->shouldWriteLong($this->mp + 0xfe8 + $i * 4, 0);
            $this->shouldWriteLong($this->mp + 0xfe8 + 0x60 + $i * 4, 0);
        }
        $this->shouldWriteLong($this->mp + 0xfe8 + 6 * 4, 0xac400020);
        $this->shouldWriteLong($this->mp + 0xfe8 + 0x60 + 6 * 4, 0xac400420);
        $this->shouldWriteLong($this->mp + 0xfe8 + 7 * 4, 0xac500000);
        $this->shouldWriteLong($this->mp + 0xfe8 + 0x60 + 7 * 4, 0xac500400);
        $this->shouldWriteLong($this->mp + 0x10a8, 0xac600020);
        $this->shouldWriteLong($this->mp + 0x10ac, 0xac600820);
        $this->shouldWriteLong($this->mp + 0xfcc, 0xac600020);
        for ($i = 0; $i < 24; $i++) {
            $this->shouldWriteByte($this->mp + 0xf90 + $i, 0);
        }
        $this->shouldWriteByte($this->mp + 0xf90 + 6, ord('r'));
        $this->shouldWriteByte($this->mp + 0xf90 + 7, ord('e'));
        $this->shouldCall('_mpdrv_set_dreq_ns')->with(6);
        $this->shouldCall('_mpdrv_set_end_ns');
        $this->shouldWriteLong($this->mp + 0xfc0, 1);
        $this->shouldWriteLong($this->regs + 0x8c, 0x615540ff);
        $this->shouldWriteLong($this->regs + 0x10, 0);
        $this->shouldWriteLong($this->regs + 0x80, 0xc3500100);
        $this->shouldWriteLong($this->regs + 0x14, 1);
        $this->shouldReturn(0);
    }
};
