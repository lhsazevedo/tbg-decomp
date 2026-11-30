<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_an_entrys_name(): void
    {
        $entry = $this->addressOf('_var_settings_8c174164') + 0x2c + 0xa0 + 3 * 0x10;
        $name = $this->alloc(4);
        $this->initUint8($name, 4);
        $this->initUint8($name + 1, 5);
        $this->initUint8($name + 2, 6);

        $this->call('_CabinetSetRankName_8c0246c2')->with(1, 3, $name);

        $this->shouldWriteByte($entry + 1, 4);
        $this->shouldWriteByte($entry + 2, 5);
        $this->shouldWriteByte($entry + 3, 6);
    }
};
