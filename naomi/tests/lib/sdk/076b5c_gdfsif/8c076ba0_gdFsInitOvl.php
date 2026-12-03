<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_takes_gdfs_table_and_inits_through_it(): void
    {
        $this->setSize('_gdg_fs_lif_tbl', 0x7c);
        $tbl = $this->addressOf('_gdg_fs_lif_tbl');
        $init = $this->alloc(4);
        $this->initUint32($tbl + 12, $init);
        $work = $this->alloc(0x100);
        $dirbuf = $this->alloc(0x100);

        $this->call('_gdFsInitOvl')->with(8, $work, 64, $dirbuf);

        $this->shouldWriteLongTo('_gdl_fs_lif', $tbl);
        // the fifth argument goes on the stack
        $this->shouldCall($init)->with(8, $work, 64, $dirbuf, $tbl)->andReturn(0);
        $this->shouldReturn(0);
    }
};
