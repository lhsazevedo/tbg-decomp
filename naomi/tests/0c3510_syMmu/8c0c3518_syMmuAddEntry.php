<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const MMUCR = 0xff000010;
    private const ADDARY = 0xf6000000;
    private const DATARY = 0xf7000000;

    /* MMUCR.URB = urb; entries urb.. valid up to (not including) free */
    private function given(int $urb, int $free): void
    {
        $this->initUint32(self::MMUCR, 0xfc000005 | ($urb << 18) | (0x3f << 10));
        for ($i = $urb; $i < $free && $i < 0x40; $i++) {
            $this->initUint32(self::ADDARY + ($i << 8), 0x12345500 | 0x100);
        }
        if ($free < 0x40) {
            $this->initUint32(self::ADDARY + ($free << 8), 0x12345400 | 0xff & ~0x100);
        }
    }

    private function shouldAdd(int $page, int $address, int $data): void
    {
        $this->shouldWriteLong(self::ADDARY + ($page << 8), $address);
        $this->shouldWriteLong(self::DATARY + ($page << 8), $data);
        $this->shouldReturn($page);
    }

    public function test_1k_page_at_urb(): void
    {
        $this->given(0x05, 0x05);

        $this->call('_syMmuAddEntry')->with(0xacfedcba, 0x7654abcd, 1);

        // V; V, C, D, SH and 0x30 (SZ0, PR 1)
        $this->shouldAdd(0x05, 0x7654a900, 0x0cfedc00 | 0x13e);
    }

    public function test_4k_page_past_valid_entries(): void
    {
        $this->given(0x02, 0x06);

        $this->call('_syMmuAddEntry')->with(0xacfedcba, 0x7654abcd, 2);

        $this->shouldAdd(0x06, 0x7654a900, 0x0cfed000 | 0x10 | 0x13e);
    }

    public function test_64k_page(): void
    {
        $this->given(0x00, 0x00);

        $this->call('_syMmuAddEntry')->with(0xacfedcba, 0x7654abcd, 3);

        $this->shouldAdd(0x00, 0x7654a900, 0x0cfe0000 | 0x80 | 0x13e);
    }

    public function test_1m_page_at_last_entry(): void
    {
        $this->given(0x3c, 0x3f);

        $this->call('_syMmuAddEntry')->with(0xacfedcba, 0x7654abcd, 4);

        $this->shouldAdd(0x3f, 0x7654a900, 0x0cf00000 | 0x90 | 0x13e);
    }

    public function test_full(): void
    {
        $this->given(0x3d, 0x40);

        $this->call('_syMmuAddEntry')->with(0xacfedcba, 0x7654abcd, 1);

        $this->shouldReturn(0xff);
    }

    public function test_urb_past_the_entries(): void
    {
        // URB is 6 bits, so at most 0x3f; 0x3f with entry 0x3f valid is full.
        $this->given(0x3f, 0x40);

        $this->call('_syMmuAddEntry')->with(0xacfedcba, 0x7654abcd, 1);

        $this->shouldReturn(0xff);
    }
};
