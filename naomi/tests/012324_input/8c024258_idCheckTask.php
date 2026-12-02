<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_0_reads_the_code(): void
    {
        $state = $this->alloc(0x30);
        $this->initUint32($state, 0);

        $this->call('_idCheckTask_8c024258')->with($this->alloc(0x20), $state);

        $this->shouldCall('_idCodeStep_8c02416c')->with($state);
    }

    public function test_1_shows_the_ids(): void
    {
        $state = $this->alloc(0x30);
        $this->initUint32($state, 1);

        $this->call('_idCheckTask_8c024258')->with($this->alloc(0x20), $state);

        $this->shouldCall('_idShowStep_8c024110')->with($state);
    }
};
