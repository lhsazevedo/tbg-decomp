<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function shouldCopy(int $axis, int $offset): void
    {
        $this->setSize('__slow_mvn', 4);
        $result = $this->alloc(4);
        $src = $this->addressOf('_var_settings_8c174164') + $offset;

        // SHC passes the return area's address at @(0,R15); r5-r7 are unused.
        $this->call('_CabinetGetAxisRange_8c0249e4')->with($axis, 0, 0, 0, $result);

        $this->shouldCall('__slow_mvn')->do(function () use ($result, $src) {
            if ($this->registers[1]->value !== $result
                || $this->registers[2]->value !== $src
                || $this->registers[0]->value !== 4) {
                throw new \Exception('__slow_mvn: unexpected operands');
            }
        });
    }

    public function test_0_steering(): void
    {
        $this->shouldCopy(0, 0x1c);
    }

    public function test_1_accelerator(): void
    {
        $this->shouldCopy(1, 0x20);
    }

    public function test_2_brake(): void
    {
        $this->shouldCopy(2, 0x24);
    }

    public function test_others_copy_nothing(): void
    {
        $this->call('_CabinetGetAxisRange_8c0249e4')->with(3, 0, 0, 0, $this->alloc(4));
    }
};
