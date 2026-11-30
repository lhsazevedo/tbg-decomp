<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function menu(int $credits, int $coins): int
    {
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20'), $credits);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 4, $coins);
        return $this->addressOf('_var_menuState_8c1bc7a8');
    }

    public function test_a_credit_moves_to_next(): void
    {
        $menu = $this->menu(1, 0);

        $this->call('_setStateByCredit_8c02bcf4')->with(15, 12);

        $this->shouldWriteLong($menu + 0x18, 15);
    }

    public function test_a_coin_moves_to_next(): void
    {
        $menu = $this->menu(0, 1);

        $this->call('_setStateByCredit_8c02bcf4')->with(15, 12);

        $this->shouldWriteLong($menu + 0x18, 15);
    }

    public function test_none_moves_to_no_credit(): void
    {
        $menu = $this->menu(0, 0);

        $this->call('_setStateByCredit_8c02bcf4')->with(15, 12);

        $this->shouldWriteLong($menu + 0x18, 12);
    }

    public function test_none_stays_on_minus_one(): void
    {
        $this->menu(0, 0);

        $this->call('_setStateByCredit_8c02bcf4')->with(15, -1);
    }
};
