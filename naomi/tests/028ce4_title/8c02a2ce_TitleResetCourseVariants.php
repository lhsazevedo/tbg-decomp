<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_resets(): void
    {
        $variants = $this->addressOf('_var_courseVariants_8c1d9138');

        $this->call('_TitleResetCourseVariants_8c02a2ce');

        $this->shouldWriteLong($variants, 0);
        $this->shouldWriteLong($variants + 4, -1);
    }
};
