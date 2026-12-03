<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_finishes_and_drops_the_interface(): void
    {
        $lif = $this->alloc(0x7c);
        $finish = $this->alloc(4);
        $this->initUint32($lif + 20, $finish);
        $this->initUint32($this->addressOf('_gdl_fs_lif'), $lif);

        $this->call('_gdFsFinish');

        $this->shouldCall($finish);
        $this->shouldWriteLongTo('_gdl_fs_lif', 0);
    }

    public function test_without_an_interface(): void
    {
        $this->initUint32($this->addressOf('_gdl_fs_lif'), 0);

        $this->call('_gdFsFinish');
    }
};
