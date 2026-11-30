<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_queues_a_command(): void
    {
        $data = $this->alloc(4);
        for ($i = 0; $i < 3; $i++) {
            $this->initUint8($data + $i, 0x40 + $i);
        }
        $this->initUint32($this->addressOf('_var_8c253450'), 0);

        $this->call('_FUN_8c0489e2')->with(0x86, 3, $data);
        for ($i = 0; $i < 3; $i++) {
            $this->shouldWriteByte($this->addressOf('_var_8c253459') + $i, 0x40 + $i);
        }
        // the count after the copy, not the size
        $this->shouldWriteLong($this->addressOf('_var_8c253454'), 0xffffffff);
        $this->shouldWriteByte($this->addressOf('_var_8c253458'), 0x86);
    }
};
