<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function initLif(int $offset): int
    {
        $lif = $this->alloc(0x7c);
        $func = $this->alloc(4);
        $this->initUint32($lif + $offset, $func);
        $this->initUint32($this->addressOf('_gdl_fs_lif'), $lif);
        return $func;
    }

    public function test_calls_the_interface(): void
    {
        $func = $this->initLif(28);
        $arg0 = 0x1234;
        $arg1 = 0x8;
        $arg2 = 0x8c300000;

        $this->call('_gdFsReadW')->with($arg0, $arg1, $arg2);

        $this->shouldCall($func)->with($arg0, $arg1, $arg2)->andReturn(0x8c301000);
        $this->shouldReturn(0x8c301000);
    }

    public function test_without_an_interface(): void
    {
        $this->initUint32($this->addressOf('_gdl_fs_lif'), 0);
        $arg0 = 0x1234;
        $arg1 = 0x8;
        $arg2 = 0x8c300000;

        $this->call('_gdFsReadW')->with($arg0, $arg1, $arg2);

        $this->shouldReturn(0x0);
    }
};
