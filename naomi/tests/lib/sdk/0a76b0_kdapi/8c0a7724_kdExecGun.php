<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// Past this, the command goes through kdgSDCKBEnableWork's P2 (0xa0000000)
// mirror, which sh4objtest does not map: the rest is untested.
return new class extends TestCase {
    public function test_no_gun_to_read(): void
    {
        $this->initUint32($this->addressOf('_kdgGunReadPort'), 0);

        $this->call('_kdExecGun');
    }
};
