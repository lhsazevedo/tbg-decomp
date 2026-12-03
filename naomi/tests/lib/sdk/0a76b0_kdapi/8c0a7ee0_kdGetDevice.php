<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_device(): void
    {
        $this->call('_kdGetDevice')->with(7);

        $this->shouldReturn($this->addressOf('_kdgDevice') + 7 * 0x18);
    }
};
