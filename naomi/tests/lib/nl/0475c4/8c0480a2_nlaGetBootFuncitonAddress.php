<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function table(int $slot, int $entry): void
    {
        $table = $this->alloc(0x50);
        $this->initUint32($this->addressOf('_var_8c2528fc'), $table);
        $this->initUint32($table + $slot, $entry);
    }

    public function test_returns_the_slot(): void
    {
        $this->table(0x14, 0xcafe0001);

        $this->call('_nlaGetBootFuncitonAddress')->with(5);
        $this->shouldReturn(0xcafe0001);
    }
};
