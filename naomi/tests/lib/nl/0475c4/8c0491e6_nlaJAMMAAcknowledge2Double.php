<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // the frame, measured
    private int $frame = 0xffffa8;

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

    public function test_sends_and_reads_the_acknowledge(): void
    {
        $this->outputs();
        $command = $this->alloc(4);
        $this->initUint8($command, 0x10);
        $this->initUint8($command + 1, 0x11);

        $this->call('_nlaJAMMAAcknowledge2Double')->with(5, 2, 2, $command);
        $this->shouldSend([0x35, 0x77, 1, 2, 3, 5, 2, 0x10, 0x11], 3, 0xffffffff);
        $data = $this->shouldReadInputs();
        $this->shouldReturn($data + 21);
    }

    public function test_refuses_more_than_12_bytes(): void
    {
        $this->call('_nlaJAMMAAcknowledge2Double')->with(5, 2, 13, 0);
        $this->shouldReturn(0xffffffff);
    }

    public function test_refuses_a_negative_length(): void
    {
        $this->call('_nlaJAMMAAcknowledge2Double')->with(5, 2, 0xffffffff, 0);
        $this->shouldReturn(0xffffffff);
    }
};
