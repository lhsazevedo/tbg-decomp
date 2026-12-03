<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function check(int $data, int $cacheCtrl, int $written): void
    {
        $this->initUint32(0xf7000000 + (0x12 << 8), $data);

        $this->call('_syMmuCacheCtrl')->with(0x12, $cacheCtrl);

        $this->shouldWriteLong(0xf7000000 + (0x12 << 8), $written);
    }

    public function test_write_back(): void
    {
        $this->check(0x0cfedd36, 0x09, 0x0cfedd3f);
    }

    public function test_write_through(): void
    {
        $this->check(0x0cfedd3f, 0x08, 0x0cfedd3e);
    }

    public function test_uncached(): void
    {
        $this->check(0x0cfedd3f, 0x00, 0x0cfedd36);
    }

    public function test_ignores_an_invalid_page(): void
    {
        $this->call('_syMmuCacheCtrl')->with(0x40, 0x09);
    }
};
