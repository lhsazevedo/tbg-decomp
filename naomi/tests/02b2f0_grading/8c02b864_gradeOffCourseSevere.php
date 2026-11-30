<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_ARCADE_PENALTIES: -30 (DC -200). NAOMI_CHANGE_RELINE_BUS: the
 * run goes to phase 6 (reline) instead of locking out collisions; relining
 * to the first stop (point 99) costs another 30, floored at 0.
 */
return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_var_hudState_8c22643c', 0x40);
        $this->setSize('_CabinetSubtractTally_8c0246ea', 4);
    }

    public function test_offense_code_0x30000_relines(): void
    {
        $this->resolveSymbols();
        $runState = $this->addressOf('_var_runState_8c2285c4');
        $this->initUint32($this->addressOf('_var_offCourseBits_8c228680'), 0x30000);
        $this->initUint32($this->addressOf('_var_hudState_8c22643c') + 0x3c, 3);

        $this->call('_gradeOffCourseSevere_8c02b864');

        $this->shouldCall('_adjustPoints_8c02b464')->with(8, -30 & 0xffffffff);
        $this->shouldCall('_armCooldowns_8c02b578')->with(2);
        $this->shouldWriteLong($runState + 0x00, 6);
    }

    public function test_relining_to_the_first_stop_costs_more(): void
    {
        $this->resolveSymbols();
        $runState = $this->addressOf('_var_runState_8c2285c4');
        $this->initUint32($this->addressOf('_var_offCourseBits_8c228680'), 0x30000);
        $this->initUint32($this->addressOf('_var_hudState_8c22643c') + 0x3c, 99);
        $this->initUint32($runState + 0x0c, 50);

        $this->call('_gradeOffCourseSevere_8c02b864');

        $this->shouldCall('_adjustPoints_8c02b464')->with(8, -30 & 0xffffffff);
        $this->shouldCall('_armCooldowns_8c02b578')->with(2);
        $this->shouldWriteLong($runState + 0x00, 6);
        $this->shouldCall('_adjustPoints_8c02b464')->with(8, -30 & 0xffffffff);
        $this->shouldCall('_CabinetSubtractTally_8c0246ea')->with(-30 & 0xffffffff);
        $this->shouldCall('_armCooldowns_8c02b578')->with(2);
        $this->shouldWriteLongTo('_var_cooldownCollision_8c228690', 0x7fff);
    }

    public function test_relining_to_the_first_stop_floors_the_points(): void
    {
        $this->resolveSymbols();
        $runState = $this->addressOf('_var_runState_8c2285c4');
        $this->initUint32($this->addressOf('_var_offCourseBits_8c228680'), 0x30000);
        $this->initUint32($this->addressOf('_var_hudState_8c22643c') + 0x3c, 99);
        $this->initUint32($runState + 0x0c, -5 & 0xffffffff);

        $this->call('_gradeOffCourseSevere_8c02b864');

        $this->shouldCall('_adjustPoints_8c02b464')->with(8, -30 & 0xffffffff);
        $this->shouldCall('_armCooldowns_8c02b578')->with(2);
        $this->shouldWriteLong($runState + 0x00, 6);
        $this->shouldCall('_adjustPoints_8c02b464')->with(8, -30 & 0xffffffff);
        $this->shouldCall('_CabinetSubtractTally_8c0246ea')->with(-30 & 0xffffffff);
        $this->shouldWriteLong($runState + 0x0c, 0);
        $this->shouldCall('_armCooldowns_8c02b578')->with(2);
        $this->shouldWriteLongTo('_var_cooldownCollision_8c228690', 0x7fff);
    }

    public function test_other_offense_code_is_a_no_op(): void
    {
        $this->initUint32($this->addressOf('_var_offCourseBits_8c228680'), 0x20000);

        $this->call('_gradeOffCourseSevere_8c02b864');
    }

    public function test_zero_is_a_no_op(): void
    {
        $this->initUint32($this->addressOf('_var_offCourseBits_8c228680'), 0);

        $this->call('_gradeOffCourseSevere_8c02b864');
    }
};
