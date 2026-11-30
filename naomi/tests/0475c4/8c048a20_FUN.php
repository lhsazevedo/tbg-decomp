<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // the command frame, measured
    private int $frame = 0xffff9c;

    private function resolveSymbols(): void
    {
        $this->setSize('_njWaitVSync', 4);
        $this->setSize('_mpdrv_setcmd', 4);
        $this->setSize('_kdGetStatus', 4);
        $this->setSize('_kdGetDevice', 4);
    }

    private function command(int $op, int $id): void
    {
        $frame = $this->frame;
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_mpdrv_setcmd')->with(0, 0x86, 0, 0, $frame, 1)->do(function () use ($frame, $op) {
            if ($this->readUInt32($frame)->value !== $op) {
                throw new \Exception('frame ' . dechex($this->readUInt32($frame)->value));
            }
        })->andReturn($id);
    }

    public function test_reads_the_eeprom(): void
    {
        $this->resolveSymbols();
        $image = $this->addressOf('_var_8c2526e4');
        $device = $this->alloc(12);
        $data = $this->alloc(0x84);
        $this->initUint32($device + 8, $data);
        for ($i = 0; $i < 0x80; $i++) {
            $this->initUint8($data + 4 + $i, ($i * 7) & 0xff);
        }

        $this->call('_FUN_8c048a20');
        $this->shouldCall('_njWaitVSync');
        $this->command(1, -1);
        $this->command(1, 5);
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_kdGetStatus')->with(0, 5)->andReturn(0);
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_kdGetStatus')->with(0, 5)->andReturn(1);
        $this->command(3, 6);
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_kdGetStatus')->with(0, 6)->andReturn(1);
        $this->shouldCall('_kdGetDevice')->with(0)->andReturn($device);
        for ($i = 0; $i < 0x80; $i++) {
            $this->shouldWriteByte($image + $i, ($i * 7) & 0xff);
        }
        for ($i = 0; $i < 18; $i++) {
            $this->shouldWriteByte($this->addressOf('_var_8c2526c0') + $i, ($i * 7) & 0xff);
        }
        for ($i = 0; $i < 18; $i++) {
            $this->shouldWriteByte($this->addressOf('_var_8c2526d2') + $i, (($i + 18) * 7) & 0xff);
        }
        $this->shouldCall('_FUN_8c048484');
    }
};
