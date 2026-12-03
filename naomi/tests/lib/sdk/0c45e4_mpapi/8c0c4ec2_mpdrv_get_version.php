<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('__mp_MajorVersion', 4);
        $this->setSize('__mp_MinorVersion', 4);
        $this->initUint32($this->addressOf('__mp_MajorVersion'), 1);
        $this->initUint32($this->addressOf('__mp_MinorVersion'), 0x23);
    }

    public function test_both(): void
    {
        $this->resolveSymbols();
        $major = $this->alloc(4);
        $minor = $this->alloc(4);

        $this->call('_mpdrv_get_version')->with($major, $minor);

        $this->shouldWriteLong($major, 1);
        $this->shouldWriteLong($minor, 0x23);
    }

    public function test_null_pointers_are_skipped(): void
    {
        $this->resolveSymbols();

        $this->call('_mpdrv_get_version')->with(0, 0);
    }
};
