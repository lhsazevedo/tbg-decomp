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

    public function test_no_function(): void
    {
        $this->table(0x34, 0);

        $this->call('_nlaCredirServiceModeChange');
        $this->shouldReturn(0);
    }

    public function test_calls_the_boot_rom_slot(): void
    {
        $this->table(0x34, 0xcafe0001);

        $this->call('_nlaCredirServiceModeChange');
        $this->shouldCall(0xcafe0001)->andReturn(42);
        $this->shouldReturn(42);
    }
};
