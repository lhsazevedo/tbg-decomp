<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_loads_a_256_square_texture_from_memory_and_frees_it(): void
    {
        foreach (['_njSetTextureInfo', '_njSetTextureName', '_njLoadTexture', '_syFree'] as $fn) {
            $this->setSize($fn, 4);
        }
        $data = $this->alloc(0x10);
        $tex = $this->alloc(0x40);

        $this->call('_CabinetLoadTexture_8c023fd4')->with($data, $tex, 0x1234);

        $this->shouldCall('_njSetTextureInfo')->with($tex, $data, 0x102, 256, 256);
        $this->shouldCall('_njSetTextureName')->with($tex + 0x2c, $tex, 0x1234, 0x40800000);
        $this->shouldCall('_njLoadTexture')->with($tex + 0x38);
        $this->shouldCall('_syFree')->with($data);
    }
};
