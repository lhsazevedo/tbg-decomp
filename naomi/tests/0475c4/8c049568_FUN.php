<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function backup(): int
    {
        $sram = $this->alloc(0xf8);
        $this->initUint32($this->addressOf('_var_8c252678'), $sram);
        return $sram;
    }

    public function test_restores_the_credit_counts(): void
    {
        $sram = $this->backup();
        $credit = $this->addressOf('_var_8c252a58');
        for ($i = 0; $i < 56; $i++) {
            $this->initUint32($sram + 8 + $i * 4, 0x1000 + $i);
        }

        $this->call('_FUN_8c049568');
        for ($i = 0; $i < 56; $i++) {
            $this->shouldWriteLong($credit + $i * 4, 0x1000 + $i);
        }
    }
};
