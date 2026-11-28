<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_keeps_menu_group_a(): void
    {
        $this->setSize('_var_menuState_8c1bc7a8', 0x18);
        $this->setSize('_var_resourceGroup_8c2263a8', 0xc);
        $this->setSize('_var_currentSysResGroupInfo_8c225fb0', 4);

        $this->call('_ResGroupFreeAll_8c016108');

        $this->shouldCall('_CourseMenuFreeResourceGroup_8c0185c4')
            ->with($this->addressOf('_var_menuState_8c1bc7a8') + 0x0c);
        $this->shouldCall('_CourseMenuFreeResourceGroup_8c0185c4')
            ->with($this->addressOf('_var_resourceGroup_8c2263a8'));
        $this->shouldCall('_MessageBoxFreeTextboxes_8c02af32');
        $this->shouldWriteLong($this->addressOf('_var_currentSysResGroupInfo_8c225fb0'), -1);
    }
};
