<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function coin(int $coin, int $result): void
    {
        $this->setSize('_nlaGetCreditSound', 4);

        $this->call('_coinInserted_8c024b44');

        $this->shouldCall('_nlaGetCreditSound')->andReturn($coin);
        $this->shouldReturn($result);
    }

    public function test_1_is_a_coin(): void
    {
        $this->coin(1, 1);
    }

    public function test_2_is_a_coin(): void
    {
        $this->coin(2, 1);
    }

    public function test_0_is_none(): void
    {
        $this->coin(0, 0);
    }

    public function test_3_is_none(): void
    {
        $this->coin(3, 0);
    }
};
