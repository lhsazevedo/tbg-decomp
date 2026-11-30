<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_starts_the_game(): void
    {
        foreach (['_SndStartAdxFadeOut_8c010bae', '_var_midiHandles_8c0fcd28', '_sdMidiPlay',
            '_CabinetApplyVolume_8c024294', '_CabinetStartPlay_8c024976'] as $symbol) {
            $this->setSize($symbol, 8);
        }
        $this->initUint32($this->addressOf('_var_midiHandles_8c0fcd28') + 4, 0x0c0ffee0);
        $menu = $this->addressOf('_var_menuState_8c1bc7a8');

        $this->call('_acceptStart_8c02c290');

        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(0);
        $this->shouldCall('_SndStartAdxFadeOut_8c010bae')->with(1);
        $this->shouldCall('_sdMidiPlay')->with(0x0c0ffee0, 1, 0, 0);
        $this->shouldWriteLong($menu + 0x18, 16);
        $this->shouldWriteLong($menu + 0x68, 0);
        $this->shouldCall('_CabinetApplyVolume_8c024294')->with(1);
        $this->shouldWriteLong($menu + 0x78, 1);
        $this->shouldCall('_CabinetStartPlay_8c024976');
        $this->shouldWriteLong($this->addressOf('_var_gameStarted_8c1d9128'), 1);
    }
};
