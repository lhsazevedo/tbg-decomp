<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function check(int $ret): void
    {
        // checked on a copy in the frame
        $this->shouldCall('_FUN_8c048c32')->do(function () {
            $copy = $this->registers[4]->value;
            foreach ([1, 1, 0, 1] as $i => $value) {
                if ($this->readUInt32($copy + $i * 4)->value !== $value) {
                    throw new \Exception('copy ' . $i);
                }
            }
        })->andReturn($ret);
    }

    public function test_sets_valid_flags(): void
    {
        $flag = $this->addressOf('_var_8c25290c');

        $this->call('_nlaSetSystemFlagForce')->with(1, 1, 0, 1);
        $this->check(0);
        $this->shouldWriteLong($flag, 1);
        $this->shouldWriteLong($flag + 4, 1);
        $this->shouldWriteLong($flag + 8, 0);
        $this->shouldWriteLong($flag + 12, 1);
        $this->shouldReturn(0);
    }

    public function test_refuses_bad_flags(): void
    {
        $this->call('_nlaSetSystemFlagForce')->with(1, 1, 0, 1);
        $this->check(2);
        $this->shouldReturn(2);
    }
};
