<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_frees_a_loaded_group(): void
    {
        $this->setSize('_CourseMenuFreeResourceGroup_8c0185c4', 4);
        $group = $this->alloc(0x0c);
        $this->initUint32($group, 0x00c0ffe0);

        $this->call('_freeGroup_8c02a490')->with($group);

        $this->shouldCall('_CourseMenuFreeResourceGroup_8c0185c4')->with($group);
    }

    public function test_skips_an_unloaded_group(): void
    {
        $this->setSize('_CourseMenuFreeResourceGroup_8c0185c4', 4);
        $group = $this->alloc(0x0c);
        $this->initUint32($group, -1);

        $this->call('_freeGroup_8c02a490')->with($group);
    }
};
