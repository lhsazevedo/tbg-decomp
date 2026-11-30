<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_packs_the_credit_settings(): void
    {
        $conf = $this->alloc(0x44);
        $dst = $this->alloc(12);
        $this->initUint32($conf, 9);
        $this->initUint32($conf + 0x04, 2);
        $this->initUint32($conf + 0x08, 1);
        $this->initUint32($conf + 0x10, 3);
        for ($i = 0; $i < 8; $i++) {
            $this->initUint32($conf + 0x14 + $i * 4, $i + 1);
        }
        $this->initUint32($conf + 0x34, 4);
        $this->initUint32($conf + 0x38, 5);
        $this->initUint32($conf + 0x3c, 6);
        $this->initUint32($conf + 0x40, 7);

        $this->call('_FUN_8c048c74')->with($conf, $dst);
        $this->shouldWriteByte($dst + 1, 0x21);
        $this->shouldWriteByte($dst, 9);
        $this->shouldWriteByte($dst + 2, 3);
        $this->shouldWriteByte($dst + 3, 7);
        $this->shouldWriteByte($dst + 4, 4);
        $this->shouldWriteByte($dst + 5, 5);
        $this->shouldWriteByte($dst + 6, 6);
        $this->shouldWriteByte($dst + 7, 0x12);
        $this->shouldWriteByte($dst + 8, 0x34);
        $this->shouldWriteByte($dst + 9, 0x56);
        $this->shouldWriteByte($dst + 10, 0x78);
    }
};
