<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // the frame, measured
    private int $frame = 0xffffb8;

    public function test_sends_the_jvs_reset(): void
    {
        $this->setSize('_mpdrv_setcmd', 4);
        $this->initUint8($this->addressOf('_nlaOutput6149DirC'), 0x77);
        $this->initUint8($this->addressOf('_nlaOutput6149PortD'), 1);
        $this->initUint8($this->addressOf('_nlaOutput6149PortE'), 2);
        $this->initUint8($this->addressOf('_nlaOutput6149PortF'), 3);

        $this->call('_nlaJAMMAResetRequest');
        $frame = $this->frame;
        $this->shouldCall('_mpdrv_setcmd')->with(0, 0x86, 0, 0, $frame, 3)->do(function () use ($frame) {
            foreach ([0x17, 0x77, 1, 2, 3, 0, 0xff, 2, 0xf0, 0xd9, 0] as $i => $byte) {
                if ($this->readUInt8($frame + $i)->value !== $byte) {
                    throw new \Exception('frame ' . $i);
                }
            }
        });
    }
};
