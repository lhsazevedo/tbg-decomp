<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY.
return new class extends TestCase {
    public function test_stores_the_frames(): void
    {
        $this->call('_setMarkArrowFrames_8c036aee')->with(300);

        $this->shouldWriteLong($this->addressOf('_var_pendingMarkArrow_8c242e30'), 300);
    }
};
