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
        $func = $this->initLif(72);

        $this->call('_gdFsExecServer');

        $this->shouldCall($func);
    }

    public function test_without_an_interface(): void
    {
        $this->initUint32($this->addressOf('_gdl_fs_lif'), 0);

        $this->call('_gdFsExecServer');
    }
};
