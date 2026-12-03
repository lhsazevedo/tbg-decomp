<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_frees_the_pool_and_empties_every_chain(): void
    {
        $pool = $this->addressOf('_sygChainIsrPool');
        $keys = $this->addressOf('_sygChainKeyTbl');

        $this->call('_syChainInit');

        for ($i = 0; $i < 256; $i++) {
            $this->shouldWriteLong($pool + $i * 16 + 12, 0);
        }
        for ($i = 0; $i < 0xc0; $i++) {
            $this->shouldWriteLong($keys + $i * 4, 0);
        }
    }
};
