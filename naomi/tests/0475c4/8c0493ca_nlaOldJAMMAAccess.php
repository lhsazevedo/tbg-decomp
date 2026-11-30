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

    private function shouldReadInputs(): int
    {
        $this->setSize('_kdGetDevice', 4);
        $device = $this->alloc(12);
        $data = $this->alloc(0x40);
        $this->initUint32($device + 8, $data);
        for ($i = 0; $i < 16; $i++) {
            $this->initUint8($data + 5 + $i, 0x40 + $i);
        }
        $this->shouldCall('_kdGetDevice')->with(0)->andReturn($device);
        for ($i = 0; $i < 16; $i++) {
            $this->shouldWriteByte($this->addressOf('_nlaInput6149') + $i, 0x40 + $i);
        }
        return $data;
    }

    public function test_reads_the_inputs_and_sends_the_outputs(): void
    {
        $this->outputs();

        $this->call('_nlaOldJAMMAAccess');
        $this->shouldReadInputs();
        $this->shouldSend([0x31, 0x77, 1, 2, 3, 0, 0, 0], 2, 0);
        $this->shouldReturn(1);
    }
};
