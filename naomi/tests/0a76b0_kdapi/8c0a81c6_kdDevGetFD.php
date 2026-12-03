<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $info;

    private function resolveSymbols(): void
    {
        $this->info = $this->alloc(0x78);
        // storage, LCD and timer: their blocks in that order, from the top bit
        $this->initUint32($this->info, 0x0e);
    }

    public function test_first_function(): void
    {
        $this->resolveSymbols();

        $this->call('_kdDevGetFD')->with($this->info, 0x08);

        $this->shouldReturn($this->info + 4);
    }

    public function test_third_function(): void
    {
        $this->resolveSymbols();

        $this->call('_kdDevGetFD')->with($this->info, 0x02);

        $this->shouldReturn($this->info + 12);
    }

    public function test_function_missing(): void
    {
        $this->resolveSymbols();

        $this->call('_kdDevGetFD')->with($this->info, 0x01);

        $this->shouldReturn(0);
    }
};
