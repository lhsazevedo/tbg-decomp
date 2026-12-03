<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $mp;

    private function resolveSymbols(): void
    {
        $this->setSize('__mp', 4);
        $this->setSize('_vsprintf', 4);
        $this->mp = $this->alloc(0x10fc);
        $this->initUint32($this->addressOf('__mp'), $this->mp);
    }

    /** vsprintf into the static buffer, fmt and its one argument from the stack; returns that buffer. */
    private function shouldFormat(int $fmt, int $arg): \ArrayObject
    {
        $buffer = new \ArrayObject();
        $this->shouldCall('_vsprintf')->do(function () use ($buffer, $fmt, $arg) {
            $va = $this->registers[6]->value;
            if ($this->registers[5]->value !== $fmt || $this->memory->readUInt32($va)->value !== $arg) {
                throw new RuntimeException('vsprintf did not get fmt and its arguments');
            }
            $buffer['address'] = $this->registers[4]->value;
        });
        return $buffer;
    }

    public function test_debug_off(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0x10c8, 0);
        $fmt = $this->allocString("port %d\n");

        $this->call('_mpdrv_dpf')->variadic(0)->with($fmt, 7);
    }

    public function test_formats_and_hands_the_text_to_the_debug_output(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0x10c8, 1);
        $fmt = $this->allocString("port %d\n");
        $out = $this->alloc(4);
        $this->initUint32($this->addressOf('__mpdrv_dbg_out'), $out);

        $this->call('_mpdrv_dpf')->variadic(0)->with($fmt, 7);

        $buffer = $this->shouldFormat($fmt, 7);
        $this->shouldCall($out)->do(function () use ($buffer) {
            if ($this->registers[4]->value !== $buffer['address']) {
                throw new RuntimeException('the debug output did not get the formatted buffer');
            }
        });
    }

    public function test_without_a_debug_output(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->mp + 0x10c8, 1);
        $fmt = $this->allocString("port %d\n");
        $this->initUint32($this->addressOf('__mpdrv_dbg_out'), 0);

        $this->call('_mpdrv_dpf')->variadic(0)->with($fmt, 7);

        $this->shouldFormat($fmt, 7);
    }
};
