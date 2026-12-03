<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_players_sequence(): void
    {
        $work = $this->addressOf('_var_8c252964');

        $this->call('_nlaChangeCreditSequence')->with(2, 1);
        $this->shouldWriteLong($work + 8, 1);
        $this->shouldCall('_FUN_8c047fd2')->with($this->addressOf('_var_8c252920'), $work, $this->addressOf('_var_8c252a40'));
    }
};
