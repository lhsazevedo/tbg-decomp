<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function decode(int $dip, bool $ok): void
    {
        $this->initUint8($this->addressOf('_var_8c252908'), $dip);
        $src = $this->alloc(8);
        $flag = $this->alloc(20);
        foreach ([0x12, 0xa1, 0xb2, 0xc3, 0xd4] as $i => $byte) {
            $this->initUint8($src + $i, $byte);
        }

        $this->call('_FUN_8c048d64')->with($src, $flag, 3);
        $this->shouldWriteLong($flag, 3);
        $this->shouldWriteLong($flag + 12, 1);
        if (!$ok) {
            $this->shouldWriteLong($flag + 12, 0);
        }
        $this->shouldWriteLong($flag + 4, 1);
        $this->shouldWriteLong($flag + 8, 2);
        $this->shouldWriteByte($flag + 16, 0xa1);
        $this->shouldWriteByte($flag + 17, 0xb2);
        $this->shouldWriteByte($flag + 18, 0xc3);
        $this->shouldWriteByte($flag + 19, 0xd4);
        $this->shouldCall('_FUN_8c048c32')->with($flag)->andReturn(1);
        $this->shouldReturn(1);
    }

    public function test_dip_switch_1_on(): void
    {
        $this->decode(0x0d, true);
    }

    public function test_dip_switch_1_off(): void
    {
        $this->decode(0x0e, false);
    }
};
