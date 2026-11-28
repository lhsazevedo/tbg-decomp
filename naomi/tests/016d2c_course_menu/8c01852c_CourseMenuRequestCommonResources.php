<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_COMMON_RESOURCES: the arcade_common_* files.
return new class extends TestCase {
    public function test_loads_arcade_common_resources()
    {
        $this->setSize('_var_menuState_8c1bc7a8', 0x6c);

        $menuStateBase = $this->addressOf('_var_menuState_8c1bc7a8');

        $this->call('_CourseMenuRequestCommonResources_8c01852c');

        $this->shouldCall('_AsqRequestDat_8c011182')->with(
            "\\SYSTEM",
            "arcade_common_parts.dat",
            $menuStateBase + 0x04  // resourceGroupA_0x00.tanim_0x04
        );
        $this->shouldCall('_AsqRequestDat_8c011182')->with(
            "\\SYSTEM",
            "arcade_common.dat",
            $menuStateBase + 0x08  // resourceGroupA_0x00.contents_0x08
        );
        $this->shouldCall('_AsqRequestPvm_8c011ac0')->with(
            "\\SYSTEM",
            "arcade_common.pvm",
            $menuStateBase,
            1,
            0
        );
    }
};
