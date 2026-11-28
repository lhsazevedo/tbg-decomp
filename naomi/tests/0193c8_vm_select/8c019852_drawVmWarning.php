<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_drawsNothing()
    {
        // NAOMI_CHANGE_VM_SCREENS_DRAW_NOTHING
        $this->call('_drawVmWarning_8c019852');
    }
};
