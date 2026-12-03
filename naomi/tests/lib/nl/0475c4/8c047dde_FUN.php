<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function header(string $symbol, int $crc, int $size, int $rounded): void
    {
        $header = $this->addressOf($symbol);
        $this->initUint16($header, $crc);
        $this->initUint8($header + 2, $size);
        $this->initUint8($header + 3, $rounded);
    }

    private function start(int $size, int $data): void
    {
        $this->call('_FUN_8c047dde')->with($size, $data);
        $this->shouldWriteLong($this->addressOf('_var_8c2528e4'), 0);
        $this->shouldWriteLong($this->addressOf('_var_8c2528e4'), 1);
        $this->shouldWriteLong($this->addressOf('_var_8c2528f0'), $data);
        $this->shouldWriteLong($this->addressOf('_var_8c2528f4'), $size);
        $this->shouldWriteLong($this->addressOf('_var_8c2528f8'), ($size + 3) & ~3);
        $this->shouldCall('_FUN_8c047cbc');
    }

    public function test_empty(): void
    {
        $this->call('_FUN_8c047dde')->with(0, $this->alloc(4));
        $this->shouldWriteLong($this->addressOf('_var_8c2528e4'), 0);
        $this->shouldReturn(0xffffffff);
    }

    public function test_too_big(): void
    {
        // 0x2b rounds to 0x2c: two copies after the 0x2c header end past 0x80
        $this->call('_FUN_8c047dde')->with(0x2b, $this->alloc(4));
        $this->shouldWriteLong($this->addressOf('_var_8c2528e4'), 0);
        $this->shouldReturn(0xffffffff);
    }

    public function test_both_copies_good(): void
    {
        $data = $this->alloc(8);
        $this->header('_var_8c2528e8', 0x1111, 5, 8);
        $this->header('_var_8c2528ec', 0x2222, 5, 8);

        $this->start(5, $data);
        $this->shouldCall('_FUN_8c047daa')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x1111);
        $this->shouldCall('_FUN_8c047dc0')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x2222);
        $this->shouldReturn(0);
    }

    public function test_second_copy_bad(): void
    {
        $data = $this->alloc(8);
        $this->header('_var_8c2528e8', 0x1111, 5, 8);
        $this->header('_var_8c2528ec', 0x2222, 5, 8);

        $this->start(5, $data);
        $this->shouldCall('_FUN_8c047daa')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x1111);
        $this->shouldCall('_FUN_8c047dc0')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x3333);
        $this->shouldCall('_FUN_8c047daa')->with(8, $data);
        $this->shouldCall('_FUN_8c047d78');
        $this->shouldReturn(1);
    }

    public function test_first_copy_bad(): void
    {
        $data = $this->alloc(8);
        $this->header('_var_8c2528e8', 0x1111, 5, 8);
        $this->header('_var_8c2528ec', 0x2222, 5, 8);

        $this->start(5, $data);
        $this->shouldCall('_FUN_8c047daa')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x3333);
        $this->shouldCall('_FUN_8c047dc0')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x2222);
        $this->shouldCall('_FUN_8c047dc0')->with(8, $data);
        $this->shouldCall('_FUN_8c047d78');
        $this->shouldReturn(2);
    }

    public function test_both_copies_bad(): void
    {
        $data = $this->alloc(8);
        $this->header('_var_8c2528e8', 0x1111, 5, 8);
        $this->header('_var_8c2528ec', 0x2222, 5, 8);

        $this->start(5, $data);
        $this->shouldCall('_FUN_8c047daa')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x3333);
        $this->shouldCall('_FUN_8c047dc0')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x3333);
        $this->shouldCall('_FUN_8c047caa')->with(8, $data);
        $this->shouldCall('_FUN_8c047d78');
        $this->shouldReturn(3);
    }

    public function test_size_changed(): void
    {
        $data = $this->alloc(8);
        $this->header('_var_8c2528e8', 0x1111, 5, 8);
        $this->header('_var_8c2528ec', 0x2222, 6, 8);

        $this->start(5, $data);
        $this->shouldCall('_FUN_8c047caa')->with(8, $data);
        $this->shouldCall('_FUN_8c047d78');
        $this->shouldReturn(3);
    }
};
