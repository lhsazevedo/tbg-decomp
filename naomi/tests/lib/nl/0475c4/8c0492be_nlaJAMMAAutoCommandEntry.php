<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // the frame, measured
    private int $frame = 0xffffb4;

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

    public function test_registers_a_command(): void
    {
        $this->outputs();
        $command = $this->alloc(4);
        $this->initUint8($command, 0x10);
        $this->initUint8($command + 1, 0x20);

        $this->call('_nlaJAMMAAutoCommandEntry')->with(1, 2, $command);
        // cleared over 32 bytes first
        $this->shouldSend([0x13, 1, 2, 0x10, 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], 2, 4);
        $this->shouldReturn(4);
    }

    public function test_an_empty_command(): void
    {
        $this->outputs();

        $this->call('_nlaJAMMAAutoCommandEntry')->with(1, 0, 0);
        $this->shouldSend([0x13, 1, 0, 0], 1, 4);
        $this->shouldReturn(4);
    }
};
