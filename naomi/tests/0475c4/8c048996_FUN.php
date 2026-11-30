<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_mpdrv_setcmd', 4);
    }

    public function test_sends_the_queued_command(): void
    {
        $this->resolveSymbols();
        $this->initUint8($this->addressOf('_var_8c253458'), 0x86);
        $this->initUint32($this->addressOf('_var_8c253454'), 5);

        $this->call('_FUN_8c048996');
        $this->shouldWriteLong($this->addressOf('_var_8c253450'), 1);
        // the command byte is signed
        $this->shouldCall('_mpdrv_setcmd')->with(0, 0xffffff86, 0, 0, $this->addressOf('_var_8c253459'), 5)->andReturn(-1);
        $this->shouldCall('_mpdrv_setcmd')->with(0, 0xffffff86, 0, 0, $this->addressOf('_var_8c253459'), 5)->andReturn(3);
        $this->shouldWriteByte($this->addressOf('_var_8c253458'), 0);
        $this->shouldWriteLong($this->addressOf('_var_8c253450'), 0);
    }

    public function test_nothing_queued(): void
    {
        $this->resolveSymbols();
        $this->initUint8($this->addressOf('_var_8c253458'), 0);

        $this->call('_FUN_8c048996');
        $this->shouldWriteLong($this->addressOf('_var_8c253450'), 1);
        $this->shouldWriteLong($this->addressOf('_var_8c253450'), 0);
    }
};
