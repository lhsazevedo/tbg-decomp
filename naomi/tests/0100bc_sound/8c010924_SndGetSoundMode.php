<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_NO_SOUND_MODE_CONFIG.
return new class extends TestCase {
    public function test_does_nothing()
    {
        $this->call('_SndGetSoundMode_8c010924');
    }
};
