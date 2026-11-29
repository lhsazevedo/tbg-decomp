<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_RELINE_BUS: keeps the drive mark, stop phase and announcement
 * state across a reline.
 */
return new class extends TestCase {
    public function test_saves_the_state(): void
    {
        $this->setSize('_var_hudState_8c22643c', 0x40);
        $this->setSize('_var_driveCueState_8c2264b8', 0x20);
        $this->setSize('_memset', 4);
        $save = $this->addressOf('_var_relineSave_8c245070');
        $this->initUint32($this->addressOf('_var_hudState_8c22643c') + 0x14, 3);
        $this->initUint32($this->addressOf('_var_runState_8c2285c4') + 0x20, 2);
        $this->initUint32($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c, 1);

        $this->call('_saveReline_8c044058');

        $this->shouldCall('_memset')->with($save, 0, 12);
        $this->shouldWriteLong($save + 0x00, 3);
        $this->shouldWriteLong($save + 0x04, 2);
        $this->shouldWriteLong($save + 0x08, 1);
    }
};
