<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // The accepted types and banks end in a write to the ROM port
    // (0xa05f7000), which sh4objtest cannot map; only the refusals are tested.
    public function test_unknown_type(): void
    {
        $this->call('_nlaROMTypeSet')->with(2, 0);
        $this->shouldReturn(0);
    }

    public function test_unknown_bank(): void
    {
        $this->call('_nlaROMTypeSet')->with(1, 2);
        $this->shouldWriteLong($this->addressOf('_var_8c252900'), 0x2000);
        $this->shouldReturn(0);
    }

    public function test_unknown_bank_after_type_0(): void
    {
        $this->call('_nlaROMTypeSet')->with(0, 2);
        $this->shouldWriteLong($this->addressOf('_var_8c252900'), 0);
        $this->shouldReturn(0);
    }
};
