<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_the_latched_position(): void
    {
        $position = $this->addressOf('_kdgGunPosition');
        $this->initUint32($position, 320);
        $this->initUint32($position + 4, 240);
        $x = $this->alloc(4);
        $y = $this->alloc(4);

        $this->call('_kdGetGunPosition')->with($x, $y);

        $this->shouldWriteLong($x, 320);
        $this->shouldWriteLong($y, 240);
    }
};
