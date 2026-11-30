<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function keys(int $score, int $runScore): int
    {
        $keys = $this->alloc(0x18);
        $this->initUint32($keys + 8, $score);
        $this->initUint32($keys + 12, $runScore);
        return $keys;
    }

    public function test_a_lower_score_ranks_higher(): void
    {
        $this->call('_compareScore_8c024714')->with($this->keys(5, 4));

        $this->shouldReturn(1);
    }

    public function test_a_higher_one_lower(): void
    {
        $this->call('_compareScore_8c024714')->with($this->keys(4, 5));

        $this->shouldReturn(0);
    }

    public function test_a_tie_compares_the_times(): void
    {
        $keys = $this->keys(5, 5);

        $this->call('_compareScore_8c024714')->with($keys);

        $this->shouldCall('_compareTime_8c024758')->with($keys)->andReturn(0);
        $this->shouldReturn(0);
    }
};
