<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_saves_twice(): void
    {
        $this->call('_FUN_8c047ca0');
        $this->shouldCall('_FUN_8c047bb8');
        $this->shouldCall('_FUN_8c048b1c');
    }
};
