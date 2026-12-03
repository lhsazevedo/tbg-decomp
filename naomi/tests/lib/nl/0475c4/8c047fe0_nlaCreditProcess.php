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

    public function test_passes_its_six_arguments(): void
    {
        $this->table(0x24, 0xcafe0001);

        $this->call('_nlaCreditProcess')->with(1, 2, 3, 4, 5, 6);
        $this->shouldCall(0xcafe0001)->with(1, 2, 3, 4, 5, 6)->andReturn(42);
        $this->shouldReturn(42);
    }
};
