<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ATTRACT_GUIDE: runs the tour's phase; 1 once it is done.
return new class extends TestCase {
    private function runPhase(int $phase, string $fn, int $result): void
    {
        $state = $this->alloc(0x2c);
        $this->initUint32($state + 0x04, $phase);

        $this->call('_tourMode_8c0282b0')->with(0xbeba1337, $state);

        $this->shouldCall($fn)->with($state)->andReturn($result);
        $this->shouldReturn($result);
    }

    public function test_wait_phase(): void
    {
        $this->runPhase(0, '_tourWaitPhase_8c0281de', 0);
    }

    public function test_fade_phase_done(): void
    {
        $this->runPhase(1, '_tourFadePhase_8c028260', 1);
    }
};
