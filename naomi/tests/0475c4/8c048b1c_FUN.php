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
    }

    public function test_writes_the_eeprom(): void
    {
        $this->resolveSymbols();
        $image = $this->addressOf('_var_8c2526e4');
        $a = $this->addressOf('_var_8c2526c0');
        $b = $this->addressOf('_var_8c2526d2');
        for ($i = 0; $i < 18; $i++) {
            $this->initUint8($a + $i, 0x10 + $i);
            $this->initUint8($b + $i, 0x80 + $i);
        }
        for ($i = 36; $i < 0x80; $i++) {
            $this->initUint8($image + $i, $i);
        }

        $this->call('_FUN_8c048b1c');
        for ($i = 0; $i < 18; $i++) {
            $this->shouldWriteByte($image + $i, 0x10 + $i);
        }
        for ($i = 0; $i < 18; $i++) {
            $this->shouldWriteByte($image + 18 + $i, 0x80 + $i);
        }
        $frame = $this->frame;
        for ($block = 0; $block < 8; $block++) {
            $this->shouldCall('_njWaitVSync');
            // 0x0b, the address, 16 bytes, then the block's bytes
            $this->shouldCall('_mpdrv_setcmd')->with(0, 0x86, 0, 0, $frame, 6)->do(function () use ($frame, $block) {
                $expected = [0x0b, $block << 4, 0x10, 0];
                for ($i = 0; $i < 16; $i++) {
                    $j = $block * 16 + $i;
                    $expected[] = $j < 18 ? 0x10 + $j : ($j < 36 ? 0x80 + $j - 18 : $j);
                }
                foreach ($expected as $k => $v) {
                    if ($this->readUInt8($frame + $k)->value !== $v) {
                        throw new \Exception("frame[$k] " . dechex($this->readUInt8($frame + $k)->value));
                    }
                }
            })->andReturn(3 + $block);
            $this->shouldCall('_njWaitVSync');
            $this->shouldCall('_kdGetStatus')->with(0, 3 + $block)->andReturn(1);
            for ($i = 0; $i < 7; $i++) {
                $this->shouldCall('_njWaitVSync');
            }
        }
    }
};
