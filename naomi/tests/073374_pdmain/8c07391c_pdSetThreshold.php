<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_trigger_thresholds(): void
    {
        $this->call('_pdSetThreshold')->with(0xd0, 0x90);

        $this->shouldWriteByteTo('_pdgThOn', 0xd0);
        $this->shouldWriteByteTo('_pdgThOff', 0x90);
    }
};
