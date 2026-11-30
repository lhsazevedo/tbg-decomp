<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function shift(int $crc): int
    {
        if ($crc >= 0x80000000) {
            return (($crc * 2) + 0x10210000) & 0xffffffff;
        }
        return ($crc * 2) & 0xffffffff;
    }

    private function check(array $bytes): void
    {
        $crc = $this->alloc(4);
        $data = $this->alloc(4);
        $value = 0x8000f0ff;
        $this->initUint32($crc, $value);
        foreach ($bytes as $i => $b) {
            $this->initUint8($data + $i, $b);
        }

        $this->call('_FUN_8c048364')->with($crc, $data, count($bytes));
        foreach ($bytes as $b) {
            // the byte is signed
            $signed = $b >= 0x80 ? $b - 0x100 : $b;
            $value = (($value & 0xffffff00) + $signed) & 0xffffffff;
            $this->shouldWriteLong($crc, $value);
            for ($j = 0; $j < 8; $j++) {
                $value = $this->shift($value);
                $this->shouldWriteLong($crc, $value);
            }
        }
        for ($j = 0; $j < 8; $j++) {
            $value = $this->shift($value);
            $this->shouldWriteLong($crc, $value);
        }
    }

    public function test_bytes(): void
    {
        $this->check([0x12, 0xf3, 0x80]);
    }

    public function test_empty(): void
    {
        $this->check([]);
    }
};
