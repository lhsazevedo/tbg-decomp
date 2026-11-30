<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function read(string $fn): void
    {
        $status = $this->addressOf('_var_8c252a40');
        $conf = $this->addressOf('_var_8c252920');
        $info = $this->alloc(0x6c);
        for ($i = 0; $i < 16; $i++) {
            $this->initUint8($status + $i, 0x80 + $i);
        }
        $this->initUint32($conf + 0x04, 2);
        $this->initUint32($conf + 0x08, 1);
        $this->initUint32($conf + 0x0c, 1);
        for ($i = 0; $i < 8; $i++) {
            $this->initUint32($conf + 0x14 + $i * 4, $i + 1);
        }

        $this->call($fn)->with($info);
        // the bytes are unsigned
        for ($i = 0; $i < 16; $i++) {
            $this->shouldWriteLong($info + $i * 4, 0x80 + $i);
        }
        $this->shouldWriteLong($info + 0x40, 1);
        $this->shouldWriteLong($info + 0x44, 1);
        $this->shouldWriteLong($info + 0x48, 2);
        for ($i = 0; $i < 8; $i++) {
            $this->shouldWriteLong($info + 0x4c + $i * 4, $i + 1);
        }
    }

    public function test_copies_the_credit_state(): void
    {
        $this->read('_nlaGetCreditDataP');
    }
};
