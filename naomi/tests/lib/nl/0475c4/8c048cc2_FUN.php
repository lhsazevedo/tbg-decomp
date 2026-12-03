<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_unpacks_the_credit_settings(): void
    {
        $this->setSize('__quick_evn_mvn', 4);
        $src = $this->alloc(12);
        $conf = $this->alloc(0x44);
        foreach ([0x00, 0x21, 3, 4, 5, 6, 7, 0x12, 0x34, 0x56, 0x78] as $i => $byte) {
            $this->initUint8($src + $i, $byte);
        }

        $this->call('_FUN_8c048cc2')->with($src, $conf, 1);
        // the maximum credits per country, copied to the frame
        $this->shouldCall('__quick_evn_mvn')->do(function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            $len = $this->registers[0]->value;
            for ($i = 0; $i < $len; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        });
        $this->shouldWriteLong($conf + 0x04, 2);
        $this->shouldWriteLong($conf + 0x08, 1);
        $this->shouldWriteLong($conf, 24);
        $this->shouldWriteLong($conf + 0x10, 3);
        $this->shouldWriteLong($conf + 0x40, 4);
        $this->shouldWriteLong($conf + 0x34, 5);
        $this->shouldWriteLong($conf + 0x38, 6);
        $this->shouldWriteLong($conf + 0x3c, 7);
        for ($i = 0; $i < 8; $i++) {
            $this->shouldWriteLong($conf + 0x14 + $i * 4, $i + 1);
        }
        $this->shouldCall('_FUN_8c047f74')->with($conf)->andReturn(5);
        $this->shouldReturn(5);
    }
};
