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

    public function test_calls_the_boot_rom_slot(): void
    {
        // slot 0x10
        $this->table(0x10, 0xcafe0001);

        $this->call('_FUN_8c047f74');
        $this->shouldCall(0xcafe0001)->andReturn(42);
        $this->shouldReturn(42);
    }
};
