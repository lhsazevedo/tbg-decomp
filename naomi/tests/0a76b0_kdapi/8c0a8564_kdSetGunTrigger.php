<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_sets_the_port_to_read(): void
    {
        $this->call('_kdSetGunTrigger')->with(2);

        $this->shouldWriteLong($this->addressOf('_kdgGunReadPort'), 3);
    }
};
