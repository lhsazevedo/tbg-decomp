<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ATTRACT_GUIDE: done once the fade has finished.
return new class extends TestCase {
    public function test_fading(): void
    {
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1);

        $this->call('_tourFadePhase_8c028260')->with($this->alloc(0x2c));

        $this->shouldReturn(0);
    }

    public function test_faded(): void
    {
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);

        $this->call('_tourFadePhase_8c028260')->with($this->alloc(0x2c));

        $this->shouldReturn(1);
    }
};
