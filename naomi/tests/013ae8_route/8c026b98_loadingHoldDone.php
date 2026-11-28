<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_LOADING_SCREEN: done once the screen's timer runs out.
return new class extends TestCase {
    public function test_holds_while_the_timer_runs(): void
    {
        $this->runWithTimer(1, 0);
    }

    public function test_done_at_zero(): void
    {
        $this->runWithTimer(0, 1);
    }

    public function test_done_below_zero(): void
    {
        $this->runWithTimer(-1, 1);
    }

    private function runWithTimer(int $timer, int $done): void
    {
        $this->initUint32($this->addressOf('_var_loadingScreen_8c1a7624') + 0x0c, $timer & 0xffffffff);

        $this->call('_loadingHoldDone_8c026b98');

        $this->shouldReturn($done);
    }
};
