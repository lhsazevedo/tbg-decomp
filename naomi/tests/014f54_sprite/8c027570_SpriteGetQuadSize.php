<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_size_of_the_entry_the_offset_points_at()
    {
        $this->setSize('__slow_mvn', 4);

        $sheet = $this->alloc(0x40);
        $this->initUint32($sheet + 0x00, 0x10);
        // The offset's low two bits are dropped.
        $this->initUint32($sheet + 0x04, 0x23);
        $this->initUint16($sheet + 0x24, 0x80);
        $this->initUint16($sheet + 0x26, 0x40);
        $result = $this->alloc(4);

        // SHC passes the return area's address at @(0,R15); r6/r7 are unused.
        $this->call('_SpriteGetQuadSize_8c027570')->with($sheet, 1, 0, 0, $result);

        $local = 0xfffff0;
        $this->shouldWriteWord($local, 0x80);
        $this->shouldWriteWord($local + 2, 0x40);
        $this->shouldCall('__slow_mvn')->do(function () use ($local, $result) {
            if ($this->registers[1]->value !== $result
                || $this->registers[2]->value !== $local
                || $this->registers[0]->value !== 4) {
                throw new \Exception('__slow_mvn: unexpected operands');
            }
        });
    }
};
