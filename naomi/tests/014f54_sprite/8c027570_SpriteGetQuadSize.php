<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_size_of_the_entry_the_offset_points_at()
    {
        $this->setSize('__slow_mvn', 4);
        $this->onCall('__slow_mvn', function () {
            $memory = $this->getMemory();
            $memory->writeBytes($this->registers[1]->value,
                $memory->readBytes($this->registers[2]->value, $this->registers[0]->value));
        });

        $sheet = $this->alloc(0x40);
        $this->initUint32($sheet + 0x00, 0x10);
        // The offset's low two bits are dropped.
        $this->initUint32($sheet + 0x04, 0x23);
        $this->initUint16($sheet + 0x24, 0x80);
        $this->initUint16($sheet + 0x26, 0x40);

        $size = $this->allocStruct(4);
        $this->initUint16($size->address + 0, 0x80);
        $this->initUint16($size->address + 2, 0x40);

        $this->call('_SpriteGetQuadSize_8c027570')->with($sheet, 1);
        $this->shouldCall('__slow_mvn');
        $this->shouldReturn($size);
    }
};
