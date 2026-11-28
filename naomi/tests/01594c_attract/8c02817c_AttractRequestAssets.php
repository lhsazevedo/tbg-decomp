<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ATTRACT_GUIDE: add_demo's parts, contents and textures.
return new class extends TestCase {
    public function test_requests_the_add_demo_files(): void
    {
        $res = $this->addressOf('_var_8c1d9094') + 4;

        $this->call('_AttractRequestAssets_8c02817c');

        $this->shouldCall('_AsqRequestDat_8c011182')->with('\\SYSTEM', 'add_demo_parts.dat', $res + 4);
        $this->shouldCall('_AsqRequestDat_8c011182')->with('\\SYSTEM', 'add_demo.dat', $res + 8);
        $this->shouldCall('_AsqRequestPvm_8c011ac0')->with('\\SYSTEM', 'add_demo.pvm', $res, 1, 0);
    }
};
