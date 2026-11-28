<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ATTRACT_GUIDE.
return new class extends TestCase {
    public function test_advances_and_resets_the_animations(): void
    {
        $state = $this->alloc(0x2c);
        $this->initUint32($state + 0x04, 3);

        $this->call('_nextPhase_8c0282d6')->with($state);

        $this->shouldWriteLong($state + 0x04, 4);
        $this->shouldWriteLong($state + 0x10, 0);
        $this->shouldWriteLong($state + 0x14, 0);
        $this->shouldWriteFloat($state + 0x18, 0.0);
    }
};
