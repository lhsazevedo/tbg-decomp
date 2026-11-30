<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function draws(int $freePlay, string $draw): void
    {
        $this->setSize('_var_8c1d8d60', 4);
        $this->initUint32($this->addressOf('_var_8c1d8d60'), $freePlay);

        $this->call('_TitleDrawCoinStatus_8c02bcdc')->with(1);

        $this->shouldCall($draw)->with(1);
    }

    public function test_coin_play(): void
    {
        $this->draws(0, '_drawCoinPlay_8c02bcce');
    }

    public function test_free_play(): void
    {
        $this->draws(1, '_drawFreePlay_8c02bbfc');
    }
};
