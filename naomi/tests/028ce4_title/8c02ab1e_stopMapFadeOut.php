<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_fading(): void
    {
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1);

        $this->call('_stopMapFadeOut_8c02ab1e')->with(0x00c0ffe0);

        $this->shouldReturn(0);
    }

    public function test_faded(): void
    {
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);

        $this->call('_stopMapFadeOut_8c02ab1e')->with(0x00c0ffe0);

        $this->shouldReturn(1);
    }
};
