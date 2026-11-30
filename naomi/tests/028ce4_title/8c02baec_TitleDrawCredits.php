<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $menu;

    private function draws(int $freePlay, int $credits, int $coins, int $coinsPerCredit): void
    {
        $this->setSize('__quick_evn_mvn', 4);
        $this->setSize('_SpriteDraw_8c014f54', 4);
        /* adjacent: the original reads free play as var_8c1d8d20's word 16 */
        $this->setSize('_var_8c1d8d20', 0x40);
        $this->setSize('_var_8c1d8d60', 4);
        $this->menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->initUint32($this->addressOf('_var_8c1d8d60'), $freePlay);
        $this->initUint32($this->addressOf('_var_8c1d8d20'), $credits);
        $this->initUint32($this->addressOf('_var_8c1d8d20') + 4, $coins);
        $this->initUint32($this->addressOf('_var_8c1d8d20') + 8, $coinsPerCredit);

        $this->call('_TitleDrawCredits_8c02baec')->with(1);

        $this->shouldCall('__quick_evn_mvn')->do(function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        });
    }

    private function shouldDraw(float $x, int $sprite): void
    {
        $this->shouldCall('_SpriteDraw_8c014f54')->with($x, 24.0, -1.1, $this->menu, $sprite);
    }

    public function test_nothing_on_free_play(): void
    {
        $this->draws(1, 3, 0, 0);
    }

    public function test_no_credits(): void
    {
        $this->draws(0, 0, 0, 2);

        $this->shouldDraw(480.0, 4);
        $this->shouldDraw(544.0, 5);
    }

    public function test_credits(): void
    {
        $this->draws(0, 3, 0, 2);

        $this->shouldDraw(480.0, 4);
        $this->shouldDraw(544.0, 8);
    }

    public function test_more_than_9_credits_leave_the_count_out(): void
    {
        $this->draws(0, 10, 0, 2);

        $this->shouldDraw(480.0, 4);
    }

    public function test_coins_toward_the_next(): void
    {
        $this->draws(0, 3, 1, 2);

        $this->shouldDraw(480.0, 4);
        $this->shouldDraw(544.0, 8);
        $this->shouldDraw(576.0, 6);
        $this->shouldDraw(592.0, 15);
        $this->shouldDraw(608.0, 7);
    }
};
