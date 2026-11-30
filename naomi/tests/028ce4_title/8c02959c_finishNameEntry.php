<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function entry(int $timer): int
    {
        $this->setSize('_CabinetSetRankName_8c0246c2', 4);
        $entry = $this->alloc(0xc0);
        $this->initUint32($entry + 0x04, 1);
        $this->initUint32($entry + 0x08, 3);
        $this->initUint32($entry + 0x10, 2);
        $this->initUint32($entry + 0x64, $timer);
        return $entry;
    }

    public function test_waits_for_the_timer(): void
    {
        $entry = $this->entry(1);

        $this->call('_finishNameEntry_8c02959c')->with($entry);
    }

    public function test_saves_the_name_and_shows_the_ranking(): void
    {
        $entry = $this->entry(0);

        $this->call('_finishNameEntry_8c02959c')->with($entry);

        $this->shouldCall('_filterName_8c02951e')->with($entry + 0xb8);
        $this->shouldWriteLong($entry + 0x00, 4);
        $this->shouldCall('_CabinetSetRankName_8c0246c2')->with(1, 3, $entry + 0xbc);
        $this->shouldCall('_showRanking_8c0294e4')->with(2, 3, 1);
    }
};
