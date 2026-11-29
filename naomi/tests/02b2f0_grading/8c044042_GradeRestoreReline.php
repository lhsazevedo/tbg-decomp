<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_RELINE_BUS: GameEnterDrive's reline re-entry restores what
 * saveReline kept.
 */
return new class extends TestCase {
    public function test_restores_the_saved_state(): void
    {
        $this->setSize('_var_hudState_8c22643c', 0x40);
        $this->setSize('_var_driveCueState_8c2264b8', 0x20);
        $save = $this->addressOf('_var_relineSave_8c245070');
        $this->initUint32($save + 0x00, 3);
        $this->initUint32($save + 0x04, 2);
        $this->initUint32($save + 0x08, 1);

        $this->call('_GradeRestoreReline_8c044042');

        $this->shouldWriteLong($this->addressOf('_var_hudState_8c22643c') + 0x14, 3);
        $this->shouldWriteLong($this->addressOf('_var_runState_8c2285c4') + 0x20, 2);
        $this->shouldWriteLong($this->addressOf('_var_driveCueState_8c2264b8') + 0x0c, 1);
    }
};
