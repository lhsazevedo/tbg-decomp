<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const CCR = 0xff00001c;

    public function test_writes_back_the_operand_cache_and_turns_both_off(): void
    {
        $this->call('_p2_cache_set');

        $this->shouldWriteLong(self::CCR, 0);
        for ($i = 0; $i < 512; $i++) {
            $this->shouldWriteLong(0xf4000000 + $i * 0x20, 0);
        }
        $this->shouldWriteLong(self::CCR, 0x800);
        $this->shouldWriteLong(self::CCR, 0);
    }
};
