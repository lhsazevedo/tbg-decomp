<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // the frame, measured
    private int $frame = 0xffffb8;

    private function outputs(): void
    {
        $this->setSize('_mpdrv_setcmd', 4);
        $this->initUint8($this->addressOf('_nlaOutput6149DirC'), 0x77);
        $this->initUint8($this->addressOf('_nlaOutput6149PortD'), 1);
        $this->initUint8($this->addressOf('_nlaOutput6149PortE'), 2);
        $this->initUint8($this->addressOf('_nlaOutput6149PortF'), 3);
    }

    private function shouldSend(array $bytes, int $len, int $ret): void
    {
        $frame = $this->frame;
        $this->shouldCall('_mpdrv_setcmd')->with(0, 0x86, 0, 0, $frame, $len)->do(function () use ($frame, $bytes) {
            foreach ($bytes as $i => $byte) {
                if ($this->readUInt8($frame + $i)->value !== $byte) {
                    throw new \Exception('frame ' . $i);
                }
            }
        })->andReturn($ret);
    }

    public function test_requests_the_acknowledge(): void
    {
        $this->outputs();

        $this->call('_nlaJAMMAAcknowledgeRequest')->with(5);
        $this->shouldSend([0x15, 5, 0, 0], 1, 0);
    }
};
