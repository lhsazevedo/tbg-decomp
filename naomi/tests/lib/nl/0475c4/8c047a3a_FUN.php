<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function header(string $symbol, int $crc, int $size, int $rounded): void
    {
        $header = $this->addressOf($symbol);
        $this->initUint32($header, $crc);
        $this->initUint32($header + 4, $size);
        $this->initUint32($header + 8, $rounded);
    }

    private function start(int $size, int $data): void
    {
        $this->call('_FUN_8c047a3a')->with($size, $data);
        $this->shouldWriteLong($this->addressOf('_var_8c252688'), 0);
        $this->shouldWriteLong($this->addressOf('_var_8c252688'), 1);
        $this->shouldWriteLong($this->addressOf('_var_8c2526ac'), $data);
        $this->shouldWriteLong($this->addressOf('_var_8c2526b0'), $size);
        $this->shouldWriteLong($this->addressOf('_var_8c2526b4'), ($size + 3) & ~3);
        $this->shouldCall('_FUN_8c047890');
    }

    public function test_empty(): void
    {
        $this->call('_FUN_8c047a3a')->with(0, $this->alloc(4));
        $this->shouldWriteLong($this->addressOf('_var_8c252688'), 0);
        $this->shouldReturn(0xffffffff);
    }

    public function test_too_big(): void
    {
        // 0x3ef5 rounds to 0x3ef8: two copies and the 0x218 header end past 0x8000
        $this->call('_FUN_8c047a3a')->with(0x3ef5, $this->alloc(4));
        $this->shouldWriteLong($this->addressOf('_var_8c252688'), 0);
        $this->shouldReturn(0xffffffff);
    }

    public function test_both_copies_good(): void
    {
        $data = $this->alloc(8);
        $this->header('_var_8c25268c', 0x1111, 5, 8);
        $this->header('_var_8c25269c', 0x2222, 5, 8);

        $this->start(5, $data);
        $this->shouldCall('_FUN_8c0479e2')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x1111);
        $this->shouldCall('_FUN_8c0479f8')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x2222);
        $this->shouldReturn(0);
    }

    public function test_second_copy_bad(): void
    {
        $data = $this->alloc(8);
        $this->header('_var_8c25268c', 0x1111, 5, 8);
        $this->header('_var_8c25269c', 0x2222, 5, 8);

        $this->start(5, $data);
        $this->shouldCall('_FUN_8c0479e2')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x1111);
        $this->shouldCall('_FUN_8c0479f8')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x3333);
        $this->shouldCall('_FUN_8c0479e2')->with(8, $data);
        $this->shouldCall('_FUN_8c047962');
        $this->shouldReturn(1);
    }

    public function test_first_copy_bad(): void
    {
        $data = $this->alloc(8);
        $this->header('_var_8c25268c', 0x1111, 5, 8);
        $this->header('_var_8c25269c', 0x2222, 5, 8);

        $this->start(5, $data);
        $this->shouldCall('_FUN_8c0479e2')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x3333);
        $this->shouldCall('_FUN_8c0479f8')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x2222);
        $this->shouldCall('_FUN_8c0479f8')->with(8, $data);
        $this->shouldCall('_FUN_8c047962');
        $this->shouldReturn(2);
    }

    public function test_both_copies_bad(): void
    {
        $data = $this->alloc(8);
        $this->header('_var_8c25268c', 0x1111, 5, 8);
        $this->header('_var_8c25269c', 0x2222, 5, 8);

        $this->start(5, $data);
        $this->shouldCall('_FUN_8c0479e2')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x3333);
        $this->shouldCall('_FUN_8c0479f8')->with(8, $data);
        $this->shouldCall('_FUN_8c0475c4')->with($data, 8)->andReturn(0x3333);
        $this->shouldCall('_FUN_8c04787e')->with(8, $data);
        $this->shouldCall('_FUN_8c047962');
        $this->shouldReturn(3);
    }

    public function test_size_changed(): void
    {
        $data = $this->alloc(8);
        $this->header('_var_8c25268c', 0x1111, 5, 8);
        $this->header('_var_8c25269c', 0x2222, 6, 8);

        $this->start(5, $data);
        $this->shouldCall('_FUN_8c04787e')->with(8, $data);
        $this->shouldCall('_FUN_8c047962');
        $this->shouldReturn(3);
    }
};
