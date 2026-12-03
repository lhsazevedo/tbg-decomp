<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_iso9660_volume(): void
    {
        $pvd = $this->allocString("\x01CD001");

        $this->call('_gdFsCheckMedia')->with($pvd);

        $this->shouldReturn(1);
    }

    public function test_other_volume(): void
    {
        $pvd = $this->allocString("\x01CD002");

        $this->call('_gdFsCheckMedia')->with($pvd);

        $this->shouldReturn(0);
    }
};
