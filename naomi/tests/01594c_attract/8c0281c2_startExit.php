<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ATTRACT_GUIDE: next phase, both ADX streams and the screen fade out.
return new class extends TestCase {
    public function test_fades_out(): void
    {
        $state = $this->alloc(0x2c);
        $this->initUint32($state + 0x04, 0);

        $this->call('_startExit_8c0281c2')->with($state);

        $this->shouldWriteLong($state + 0x04, 1);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(0);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(1);
        $this->shouldCall('_RenderStartFadeOut_8c022b60')->with(30);
    }
};
