<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // the CRC local, measured: the same frame in both objects
    private int $crc = 0xffffdc;

    private function seed(): void
    {
        $crc = $this->crc;
        $this->shouldCall('_FUN_8c04835e')->with($crc)->do(function () use ($crc) {
            $this->memory->writeUInt32($crc, U32::of(0x12345678));
        });
    }

    public function test_reads_in_buffer_sized_pieces(): void
    {
        $buf = $this->alloc(0x20);

        $this->call('_nlaGetROMCRC')->with(0x1000, 0x30, $buf, 0x20);
        $this->seed();
        $this->shouldCall('_nlaReadROMDMA')->with(0x1000, $buf, 0x20, 1);
        $this->shouldCall('_FUN_8c048364')->with($this->crc, $buf, 0x20);
        $this->shouldCall('_nlaReadROMDMA')->with(0x1020, $buf, 0x10, 1);
        $this->shouldCall('_FUN_8c048364')->with($this->crc, $buf, 0x10);
        $this->shouldReturn(0x1234);
    }

    public function test_empty(): void
    {
        $buf = $this->alloc(0x20);

        $this->call('_nlaGetROMCRC')->with(0x1000, 0, $buf, 0x20);
        $this->seed();
        $this->shouldReturn(0x1234);
    }
};
