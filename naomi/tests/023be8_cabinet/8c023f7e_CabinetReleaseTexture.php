<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_releases_the_texlist(): void
    {
        $this->setSize('_njReleaseTexture', 4);
        $tex = $this->alloc(0x40);

        $this->call('_CabinetReleaseTexture_8c023f7e')->with($tex);

        $this->shouldCall('_njReleaseTexture')->with($tex + 0x38);
    }
};
