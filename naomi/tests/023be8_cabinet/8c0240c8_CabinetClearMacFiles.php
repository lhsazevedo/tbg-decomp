<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_empties_the_queue(): void
    {
        $queue = $this->addressOf('_var_macFiles_8c1742e8');

        $this->call('_CabinetClearMacFiles_8c0240c8');

        $this->shouldWriteLong($queue + 0x50, 0);
        for ($i = 0; $i < 10; $i++) {
            $this->shouldWriteLong($queue + $i * 4, -1);
        }
    }
};
