<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const HNDLIST = 0x1080;

    private function work(int $vblk, int $g1dmae): int
    {
        $wk = $this->alloc(0x1080 + 2 * 84);
        $this->initUint32($this->addressOf('_gd_wk'), $wk);
        $this->initUint32($wk, 1);
        $this->initUint32($this->addressOf('_gdl_chid_vblk'), $vblk);
        $this->initUint32($this->addressOf('_gdl_chid_g1dmae'), $g1dmae);
        return $wk;
    }

    private function rest(int $wk): void
    {
        $this->shouldWriteLongTo('_gdl_chid_vblk', 0);
        $this->shouldWriteLongTo('_gdl_chid_g1dmae', 0);
        for ($i = 0; $i < 2; $i++) {
            $this->shouldCall('_gdFsClose')->with($wk + self::HNDLIST + $i * 84);
        }
        $this->shouldWriteLongTo('_gd_wk', 0);
    }

    public function test_removes_the_handlers_and_closes_every_handle(): void
    {
        $wk = $this->work(3, 4);

        $this->call('_gdFsFinishG');

        $this->shouldCall('_syChainDeleteHandler')->with(3);
        $this->shouldCall('_syChainDeleteHandler')->with(4);
        $this->rest($wk);
    }

    public function test_no_handlers(): void
    {
        $wk = $this->work(0, 0);

        $this->call('_gdFsFinishG');

        $this->rest($wk);
    }
};
