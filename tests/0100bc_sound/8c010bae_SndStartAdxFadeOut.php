<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_ch0AlreadyFading()
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_adxFade_8c157a34') + 0x00, 1);

        $this->singleCall('_SndStartAdxFadeOut_8c010bae')->with(0)->run();
    }

    public function test_ignoredWhileFadingIn()
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_adxFade_8c157a34') + 0x00, 0xf0);

        $this->singleCall('_SndStartAdxFadeOut_8c010bae')->with(0)->run();
    }

    public function test_ignoredWhileFadingInUnknownStream()
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_adxFade_8c157a34') + 0x00, 0xf0);

        $this->singleCall('_SndStartAdxFadeOut_8c010bae')->with(3)->run();
    }

    public function test_armsCh0()
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_adxFade_8c157a34') + 0x00, 0b100);
        $this->initUint32($this->addressOf('_init_adxMusicVol_8c03bd88'), 660);

        $this->shouldWrite($this->addressOf('_var_adxFade_8c157a34') + 0x00, 0b101);
        // step0 = (vol0 - 300) / 90, not a power of two.
        $this->shouldCall('__divls');
        $this->shouldWrite($this->addressOf('_var_adxFade_8c157a34') + 0x04, 4);
        $this->shouldWrite($this->addressOf('_var_adxFade_8c157a34') + 0x0c, -330);

        $this->singleCall('_SndStartAdxFadeOut_8c010bae')->with(0)->run();
    }

    public function test_armsCh1()
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_adxFade_8c157a34') + 0x00, 0b100);
        $this->initUint32($this->addressOf('_init_adxVoiceVol_8c03bd8c'), 660);

        $this->shouldWrite($this->addressOf('_var_adxFade_8c157a34') + 0x00, 0b110);
        // step1 = (vol1 - 300) / 90, not a power of two.
        $this->shouldCall('__divls');
        $this->shouldWrite($this->addressOf('_var_adxFade_8c157a34') + 0x08, 4);
        $this->shouldWrite($this->addressOf('_var_adxFade_8c157a34') + 0x10, -330);

        $this->singleCall('_SndStartAdxFadeOut_8c010bae')->with(1)->run();
    }

    private function resolveSymbols(): void
    {
        // Functions
        $this->setSize('__divls', 4);

        $this->onCall('__divls', function () {
            $this->setRegister(0, $this->getRegister(1)->div($this->getRegister(0)));
        });
    }
};
