<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function keys(int $stage, int $runStage): int
    {
        $keys = $this->alloc(0x18);
        $this->initUint32($keys, $stage);
        $this->initUint32($keys + 4, $runStage);
        return $keys;
    }

    public function test_a_later_stage_ranks_higher(): void
    {
        $this->call('_compareStage_8c0246f4')->with($this->keys(4, 5));

        $this->shouldReturn(1);
    }

    public function test_an_earlier_one_lower(): void
    {
        $this->call('_compareStage_8c0246f4')->with($this->keys(5, 4));

        $this->shouldReturn(0);
    }

    public function test_a_tie_compares_the_scores(): void
    {
        $keys = $this->keys(5, 5);

        $this->call('_compareStage_8c0246f4')->with($keys);

        $this->shouldCall('_compareScore_8c024714')->with($keys)->andReturn(1);
        $this->shouldReturn(1);
    }
};
